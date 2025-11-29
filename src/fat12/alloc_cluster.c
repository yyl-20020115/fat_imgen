/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12.h"

/*
 * Finds a free cluster and sets it to the EOC mark, effectively allocating it.
 *
 * Parameters:
 *   image [in/out]
 *     A pointer to the start of the image data.
 *
 * Returns:
 *   The index to the free cluster on success, zero on failure.
 *   The value zero is not a valid cluster index on FAT systems because
 *   the first two FAT entries are reserved.
 */
uint16_t
fat12_alloc_cluster(char *image) {

    uint16_t c = fat12_find_free_cluster(image);
    if (!c)
        return 0;

    fat12_set_cluster(image, c, FAT12_EOC_MARK);
    return c;
}
