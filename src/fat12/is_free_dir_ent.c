/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12.h"

/*
 * Checks whether a directory entry is free.
 *
 * Parameters:
 *   dir_ent [in]
 *     A pointer to the directory entry.
 *
 * Returns:
 *   If the directory entry is free, the return value is nonzero.
 *   If the directory entry is not free, the return value is zero.
 */
int
fat12_is_free_dir_ent(const struct fat12_dir_ent *dir_ent) {

    unsigned char c = dir_ent->name_u.full[0];
    return c == FAT12_FREE_DIR_ENT || c == 0x00;
}
