/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12.h"

/*
 * Sets the specified cluster in the FAT (and also the redundant entry).
 *
 * Parameters:
 *   image [out]
 *     A pointer to the start of the image data.
 *   cluster [in]
 *     The index to the cluster.
 *   index [in]
 *     The index to set the FAT entry to.
 *
 * Remarks:
 *   The following assumptions are made about the file system:
 *     - There is one boot sector, preceding the FATs.
 *     - The number of FATs is FAT12_DEF_NUM_FATS (where one of them is redundant).
 *     - The number of sectors per FAT is FAT12_DEF_SECTORS_PER_FAT.
 *     - The number of bytes per sector is FAT12_DEF_BYTES_PER_SECTOR.
 *
 * Returns:
 *   Nothing.
 */
void
fat12_set_cluster(char *image,
                  uint16_t cluster,
                  uint16_t index) {

    uint16_t cluster_offset = (cluster >> 1) + cluster; /* cluster * 1.5 */
    uint16_t data;

    /* The index is ORed into the FAT as 16-bit integer (but we only want to
     * write 12 bits). For odd entries (they can't be accessed directly), this
     * means the bits have to be shifted. */
    if (cluster & 1)
        index <<= 4;

    /* Construct the new FAT entry. */
    data = *(uint16_t *)&image[0x200 + cluster_offset];
    if (cluster & 1) data &= 0x000F;
    else data &= 0xF000;
    data |= index;

    /* Set the main FAT entry (the offset to the first FAT is 0x200). */
    *(uint16_t *)&image[0x200 + cluster_offset] = data;

    /* Also set the FAT backup entry (the offset to the backup FAT is 0x1400). */
    *(uint16_t *)&image[0x1400 + cluster_offset] = data;
}
