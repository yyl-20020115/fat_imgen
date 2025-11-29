/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12.h"

/*
 * Retrieves the specified cluster from the FAT.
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
 *
 * Returns:
 *   The FAT entry (which is a cluster index).
 */
uint16_t
fat12_get_cluster(const char *image,
                  uint16_t cluster) {

    uint16_t cluster_offset = (cluster >> 1) + cluster; /* cluster * 1.5 */
    uint16_t c;

    /* Retrieve the FAT entry (the offset to the first FAT is 0x200). */
    c = *(const uint16_t *)&image[0x200 + cluster_offset];

    /* For clusters with an odd index, we've read 4 bits extra which we
     * need to shift away. For other clusters we make sure the high nibble
     * is zeroed out. */
    c = (cluster & 1 ? c >> 4 : c & 0xFFF);

    return c;
}
