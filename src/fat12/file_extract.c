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

/*
 * Extracts a file from the file system.
 *
 * Parameters:
 *   image [in]
 *     A pointer to the start of the image data.
 *   filename [in]
 *     The directory entry of the file to extract.
 *   out_filename [in]
 *     The name of the output file where the extracted file will be written to.
 *
 * Remarks:
 *   The following assumptions are made about the file system:
 *     - The number of bytes per sector is FAT12_DEF_CLUSTER_SIZE.
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
int
fat12_file_extract(char *image,
                   const char *filename,
                   const char *out_filename) {

    int rval = 0;
    const struct fat12_dir_ent *dir_ent = 0;
    struct fat12_sfn find_sfn;
    uint16_t cluster, next_cluster;
    uint32_t fsize, bytes_read = 0;
    uint32_t count;
    int is_last_cluster = 0;
    FILE *fp = 0;

    /* Find the file on the image. */
    fat12_get_sfn(filename, &find_sfn);
    dir_ent = fat12_find_file(image, &find_sfn);
    if (!dir_ent) {
        FERROR(("Couldn't find file `%s'.\n", filename));
        goto cleanup;
    }

    /* We now know the file's size. */
    fsize = dir_ent->file_size;

    /* Open the output file for writing. */
    fp = fopen(out_filename, "wb");
    if (!fp) {
        FERROR(("Couldn't open file `%s' for writing.\n", filename));
        goto cleanup;
    }

    /* If the first cluster field is set to zero, the file is empty. */
    if (!dir_ent->st_clust)
        goto success;

    /* Read the file data from the image. */
    cluster = dir_ent->st_clust;
    for (; !is_last_cluster; cluster = next_cluster, bytes_read += count) {
        void *p;
        uint32_t bytes_left = fsize - bytes_read;

        count = FAT12_DEF_CLUSTER_SIZE;
        next_cluster = fat12_get_cluster(image, cluster);
        is_last_cluster = next_cluster >= FAT12_EOC_MARK_MIN;

        /* Check if this is the last cluster to be written. */
        if (is_last_cluster) {
            if (bytes_left > FAT12_DEF_CLUSTER_SIZE) {
                error("Warning: EOC mark found prematurely, the extracted file `%s' "
                      "may be damaged.\n", out_filename);
            } else {
                /* If we have arrived at the last cluster, and if the file is not
                 * aligned on cluster boundary, then make sure we write the correct
                 * amount of bytes. */
                if (fsize & (FAT12_DEF_CLUSTER_SIZE - 1))
                    count = fsize & (FAT12_DEF_CLUSTER_SIZE - 1);
            }
        } else {
            if (bytes_left <= FAT12_DEF_CLUSTER_SIZE) {
                /* The file size indicates the last cluster was found, but no
                 * EOC mark was found in the FAT. */

                /* While there might be a problem with the FAT or the file
                 * size, we can at least still try to extract the file. */
                is_last_cluster = 1; /* Force the loop to end. */
                count = bytes_left;

                /* Now, since the EOC mark was missing, there is a slight
                 * chance the FAT entry is damaged as well.
                 * Although actually we can never be completely sure the FAT is
                 * correct, of course, since an entry may well be invalid but
                 * still point to a readable location. */
                error("Warning: No EOC mark found, the extracted file `%s' may be damaged.\n",
                      out_filename);
            }
        }

        p = fat12_get_cluster_data_pointer(image, cluster);
        if (fwrite(p, 1, count, fp) != count) {
            FERROR(("Error while writing to output file `%s'.\n",
                    out_filename));
            goto cleanup;
        }
    }

    /* FALLTHROUGH */

success:
    rval = 1;
    /* FALLTHROUGH */
cleanup:
    if (fp)
        fclose(fp);
    return rval;
}
