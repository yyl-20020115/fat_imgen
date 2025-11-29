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
 * Returns a pointer to cluster data in an image.
 *
 * Parameters:
 *   image [in]
 *     A pointer to the start of the image data.
 *   cluster [in]
 *     The index to the cluster.
 *
 * Remarks:
 *   The following assumptions are made about the file system:
 *     - There is one boot sector, preceding the FATs.
 *     - The number of FATs is 2 (where one of them is redundant).
 *     - The number of sectors per FAT is 9.
 *     - The number of bytes per sector is FAT12_DEF_BYTES_PER_SECTOR.
 *     - The number of root directory entries is FAT12_DEF_NUM_ROOT_DIR_ENTS.
 *
 * Returns:
 *   The pointer to the cluster data.
 */
char *
fat12_get_cluster_data_pointer(char *image,
                               uint16_t cluster) {

    /* Minus two because the first two FAT entries are reserved, but of
     * course we can still write to the first two clusters. */
    return image + 0x4200 + ((cluster - 2) * FAT12_DEF_CLUSTER_SIZE);
}
