/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12.h"
#include "fat12_defaults.h"

/*
 * Frees the clusters associated with the directory entry.
 *
 * Parameters:
 *   image [in/out]
 *     A pointer to the start of the image data.
 *   dir_ent [in/out]
 *     A pointer to the directory entry.
 *
 * Returns:
 *   Nothing.
 */
void
fat12_free_clusters(char *image, struct fat12_dir_ent *dir_ent) {

    uint16_t cluster, next_cluster;
    uint32_t bytes_iterated = 0;
    int is_last_cluster = 0;

    cluster = dir_ent->st_clust;
    for (;
         !is_last_cluster;
         cluster = next_cluster, bytes_iterated += FAT12_DEF_CLUSTER_SIZE) {

        uint32_t bytes_left = dir_ent->file_size - bytes_iterated;

        next_cluster = fat12_get_cluster(image, cluster);
        is_last_cluster = next_cluster >= FAT12_EOC_MARK_MIN;

        if (!is_last_cluster && bytes_left <= FAT12_DEF_CLUSTER_SIZE) {
            /* EOC mark expected but not found. */
            break;
        }

        fat12_set_cluster(image, cluster, 0);
    }
}
