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
#include <string.h>

/*
 * Searches for an entry in the root directory.
 * TODO: Support for searching in other directories than the root dir. Don't forget to update the `Remarks' below...
 *
 * Parameters:
 *   image [in]
 *     A pointer to the start of the image data.
 *   sfn [in]
 *     A pointer to a short filename structure, of which at least the members
 *     `name' and `ext' are set.
 *
 * Remarks:
 *   The following assumptions are made about the file system:
 *     - There is one boot sector, preceding the FATs.
 *     - The number of FATs is FAT12_DEF_NUM_FATS (where one of them is redundant).
 *     - The number of sectors per FAT is FAT12_DEF_SECTORS_PER_FAT.
 *     - The number of bytes per sector is FAT12_DEF_BYTES_PER_SECTOR.
 *     - The number of root directory entries is FAT12_DEF_NUM_ROOT_DIR_ENTS.
 *
 * Returns:
 *   On success, the directory entry of the file.
 *   On failure, a null pointer.
 */
struct fat12_dir_ent *
fat12_find_file(char *image,
                const struct fat12_sfn *sfn) {

    int i;

    for (i = 0; i < FAT12_DEF_NUM_ROOT_DIR_ENTS; ++i) {
        struct fat12_dir_ent *e;
        e = (struct fat12_dir_ent *)&image[0x2600 + (i * sizeof(struct fat12_dir_ent))];

        /* If the entry is free, but also tells us that following entries are
         * free, then end the iteration process. */
        if (e->name_u.full[0] == FAT12_EODEA)
            break;

        /* Skip free entries. */
        if (fat12_is_free_dir_ent(e))
            continue;

        if (memcmp(e->name_u.full, sfn->name_u.full_nnul, sizeof(e->name_u.full)) == 0)
            return e;
    }

    return 0;
}
