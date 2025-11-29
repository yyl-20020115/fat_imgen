/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12.h"
#include "fat12_defaults.h"
#include "fat12_sfn.h"
#include "error.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

/*
 * Inserts a file into the file system.
 *
 * Parameters:
 *   image [in/out]
 *     A pointer to the start of the image data.
 *   image_size [in]
 *     The size, in bytes, of the memory block pointed to by `image'.
 *   filename [in]
 *     The name of the file to insert.
 *   dst_filename [in]
 *     The destination filename used when inserting the file onto the image.
 *     If the parameter is a null pointer, then the `filename' parameter will
 *     be used instead.
 *   overwrite [in]
 *     Overwrite the file if it already exists on the image.
 *
 * Remarks:
 *   The following assumptions are made about the file system:
 *     - The number of bytes per sector is FAT12_DEF_CLUSTER_SIZE.
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
int
fat12_file_insert(char *image,
                  uint32_t image_size,
                  const char *filename,
                  const char *dst_filename,
                  int overwrite) {

    int rval = 0;
    FILE *fp = 0;
    long fsize;
    uint16_t cluster_iter, cluster_end;
    struct fat12_dir_ent *dir_ent;
    uint16_t prev_cluster, cluster = 0;
    struct fat12_sfn sfn;
    void *image_old = 0;
    int restore_image = 0;
    const char *insert_filename = dst_filename ? dst_filename : filename;
    int file_exists = 0;

    fp = fopen(filename, "rb");
    if (!fp) {
        FERROR(("Couldn't open file `%s' for reading.\n", filename));
        goto cleanup;
    }

    /* Get the file's size. */
    if (fseek(fp, 0, SEEK_END))
        goto err_fseek;
    fsize = ftell(fp);
    if (fsize < 0) {
        FERROR(("Couldn't get file size of `%s'.\n", filename));
        goto cleanup;
    }
    if (fseek(fp, 0, SEEK_SET))
        goto err_fseek;

    /* Check if a file with the same name already exists. */
    fat12_get_sfn(insert_filename, &sfn);
    dir_ent = fat12_find_file(image, &sfn);
    if (dir_ent) {
        file_exists = 1;
        if (!overwrite) {
            FERROR(("A file with the name `%s' already exists.\n", sfn.full));
            goto cleanup;
        } else {
            fat12_free_clusters(image, dir_ent);
        }
    }

    if (!dir_ent) {
        dir_ent = fat12_find_free_dir_ent(image);
        if (!dir_ent) {
            FERROR(("Could not find a free directory entry.\n"));
            goto cleanup;
        }
    }

    /* Check if the file is empty. */
    if (!fsize) {
        /* Empty file, skip writing data. */
        dir_ent->st_clust = 0;
        goto write_dir_ent;
    } else if (fsize > (long)fat12_get_free_space(image)) {
        FERROR(("File `%s' is too large.\n", filename));
        goto cleanup;
    }

    /* Write to the clusters and set the appropriate FAT entries. */
    cluster_end = (uint16_t)(fsize >> 9);
    if (fsize & (FAT12_DEF_CLUSTER_SIZE - 1))
        ++cluster_end; /* Extra cluster if fsize % FAT12_DEF_CLUSTER_SIZE != 0. */

    /* Save the old image so it can be restored if necessary (e.g. when
     * fat12_alloc_cluster() fails, and some data was already written to the
     * image). */
    image_old = malloc(image_size);
    memcpy(image_old, image, image_size);

    /* Write data to the clusters. */
    for (cluster_iter = 0; cluster_iter < cluster_end; ++cluster_iter) {
        void *p;
        int is_last_cluster = cluster_iter + 1 == cluster_end;
        uint32_t count = FAT12_DEF_CLUSTER_SIZE;

        /* Find out how many bytes to write. */
        if (is_last_cluster) {
            /* If we had a file size not divisible by FAT12_DEF_CLUSTER_SIZE, we need to
             * write less than FAT12_DEF_CLUSTER_SIZE bytes, here we calculate how many. */
            if (fsize & (FAT12_DEF_CLUSTER_SIZE - 1))
                count = fsize & (FAT12_DEF_CLUSTER_SIZE - 1);
        }

        /* Allocate a cluster. */
        prev_cluster = cluster;
        cluster = fat12_alloc_cluster(image);
        if (!cluster) {
            restore_image = 1;
            goto err_free_cluster;
        }
        if (cluster_iter == 0) {
            /* Set the first cluster in the directory entry. */
            dir_ent->st_clust = cluster;
        } else {
            /* For all iterations >0, set the previous cluster to the current one. */
            fat12_set_cluster(image, prev_cluster, cluster);
        }

        /* Write data to the cluster. */
        p = fat12_get_cluster_data_pointer(image, cluster);
        if (fread(p, 1, count, fp) != count) {
            FERROR(("Could not read data from `%s'.\n", filename));
            restore_image = 1;
            goto cleanup;
        }
    }

    /* FALLTHROUGH */

write_dir_ent:
    memcpy(dir_ent->name_u.full, sfn.name_u.full_nnul, sizeof(dir_ent->name_u.full));
    memset(&dir_ent->attrib, 0, sizeof(dir_ent->attrib));
    dir_ent->reserved = 0;
    dir_ent->st_clust_msw = 0;
    dir_ent->file_size = fsize;
    if (file_exists)
        fat12_stamp_entry(dir_ent, 0, 0, 1);
    else
        fat12_stamp_entry(dir_ent, 1, 1, 1);

    rval = 1;
    goto cleanup;

err_fseek:
    FERROR(("fseek() failed.\n"));
    goto cleanup;
err_free_cluster:
    FERROR(("Not enough free clusters.\n"));
    /* FALLTHROUGH */
cleanup:
    if (restore_image) {
        assert(image_old);
        memcpy(image, image_old, image_size);
    }
    if (image_old)
        free(image_old);
    if (fp)
        fclose(fp);
    return rval;
}
