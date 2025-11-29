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
 * Retrieves the amount of free space available on the image.
 *
 * Parameters:
 *   image [in]
 *     A pointer to the start of the image data.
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
 *   The amount of free space available, in bytes.
 */
uint32_t
fat12_get_free_space(const char *image) {

    uint32_t c = 0;
    int i;

    i = FAT12_RESERVED_FAT_ENTRIES;
    for (; i < FAT12_RESERVED_FAT_ENTRIES + FAT12_DEF_DATA_CLUSTERS; ++i)
        if (!fat12_get_cluster(image, i))
            c += FAT12_DEF_CLUSTER_SIZE;

    return c;
}
