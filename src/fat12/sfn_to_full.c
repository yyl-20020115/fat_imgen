/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12.h"
#include <assert.h>

/*
 * Converts a filename in short filename (8.3) format to a full filename (with
 * a dot preceding the extension) that is null-terminated.
 *
 * Parameters:
 *   filename [in]
 *     The filename in short filename (8.3) format. The filename and extension
 *     are a contiguous sequence of 11 characters (and thus, no dot may preceed
 *     the extension).
 *   full_filename [out]
 *     The full filename (with a dot preceding the extension), null-terminated.
 *
 * Returns:
 *   Nothing.
 */
void
fat12_sfn_to_full(const char *filename,
                  char *full_filename) {

    int i, name_end;
    const char *ext = &filename[8];

    assert(filename[0] && "Need a filename with length >0.");

    /*
     * Format the full short filename (name and extension).
     */

    for (i = 8; i > 0 && filename[--i] == ' ';) {}
    name_end = ++i;

    for (; i >= 0; --i)
        full_filename[i] = filename[i];

    for (i = 3; i > 0 && ext[--i] == ' ';) {}
    if (!i) {
        full_filename[name_end] = '\0';
        return;
    }

    full_filename[name_end++] = '.';
    full_filename[name_end + i + 1] = '\0';

    for (; i >= 0; --i)
        full_filename[name_end + i] = ext[i];
}
