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
 * Searches for a free cluster in the FAT.
 *
 * Parameters:
 *   image [in]
 *     A pointer to the start of the image data.
 *
 * Remarks:
 *   The following assumptions are made about the file system:
 *     - There is one boot sector, preceding the FATs.
 *     - The number of FATs is FAT12_DEF_NUM_FATS (where one of them is redundant).
 *     - The number of sectors per FAT is FAT12_DEF_SECTORS_PER_FAT.
 *     - The number of bytes per sector is FAT12_DEF_BYTES_PER_SECTOR.
 *
 * Returns:
 *   The index to the free cluster on success, zero on failure.
 *   The value zero is not a valid cluster index on FAT systems because
 *   the first two FAT entries are reserved.
 */
uint16_t
fat12_find_free_cluster(const char *image) {

    int i;

    i = FAT12_RESERVED_FAT_ENTRIES;
    for (; i < FAT12_RESERVED_FAT_ENTRIES + FAT12_DEF_DATA_CLUSTERS; ++i) {
        /* If a cluster entry is zero, it is free. This automatically excludes
         * cluster entries marked as bad clusters. */
        if (!fat12_get_cluster(image, i))
            return i;
    }

    return 0;
}
