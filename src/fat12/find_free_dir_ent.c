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
 * Searches for a free directory entry.
 * TODO: Extend this function to allow searching in both root directories and other directories. Don't forget to update the `Remarks' below...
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
 *   On success, a pointer to the free directory entry.
 *   On failure, a null pointer.
 */
struct fat12_dir_ent *
fat12_find_free_dir_ent(char *image) {

    int i;

    for (i = 0; i < FAT12_DEF_NUM_ROOT_DIR_ENTS; ++i) {
        struct fat12_dir_ent *e;
        e = (struct fat12_dir_ent *)&image[0x2600 + (i * sizeof(struct fat12_dir_ent))];

        if (fat12_is_free_dir_ent(e))
            return e;
    }

    return 0;
}
