/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12.h"
#include "fat12_sfn.h"
#include <string.h>
#include <ctype.h>

/*
 * Copies N characters and converts them to uppercase.
 *
 * Parameters:
 *   dst [out]
 *     A pointer to the output buffer.
 *   src [in]
 *     The input string.
 *   num [in]
 *     The amount of characters to copy.
 *
 * Remarks:
 *   The output buffer will _not_ be NUL terminated when the specified number
 *   of characters is less than the length of the input string.
 *
 * Returns:
 *   Nothing.
 */
static void
make_upper(char *dst,
           const char *src,
           size_t num) {

    size_t i;

    for (i = 0; i < num; i++)
        dst[i] = toupper(src[i]);
}

/*
 * Formats a filename for use in a FAT directory entry.
 *
 * Parameters:
 *   path [in]
 *     The name of the file.
 *   filename [out]
 *     A pointer to the buffer that will receive the filename. At least 8 bytes
 *     should be writable at the specified location.
 *
 * Remarks:
 *   The output is padded on the right with spaces.
 *   E.g.: if the filename is "test" you'll get "TEST    " as output.
 *
 * Returns:
 *   Nothing.
 */
static void
get_sfn_name(const char *path,
             char *filename) {

    const char *p = path;
    const char *ext;
    size_t l = strlen(path);
    size_t i;

    /* Skip directories, if any. */
    i = l;
    while (i--) {
        if (p[i] == '\\' || p[i] == '/') {
            p = &p[i + 1];
            break;
        }
    }

    /* Find the position of the extension, if any. */
    ext = strrchr(p, '.');

    l = strlen(p);
    for (i = 0; i < 8; i++) {
        /* Pad when the filename is too short and also when the filename's
         * extension has been reached. */
        if (i >= l || (ext && &p[i] >= ext)) {
            filename[i] = ' '; /* Padding. */
            continue;
        }

        /* Filter dot characters, they are not supported in filenames. */
        if (p[i] == '.')
            filename[i] = '_';
        else
            filename[i] = toupper(p[i]);
    }
}

/*
 * Formats a filename's extension for use in a FAT directory entry.
 *
 * Parameters:
 *   filename [in]
 *     The name of the file to get the extension from.
 *   ext [out]
 *     A pointer to the buffer that will receive the extension. At least 3
 *     bytes should be writable at the specified location.
 *
 * Remarks:
 *   The output is padded on the right with spaces.
 *   E.g.: if the extension is "ps" you'll get "PS " as output.
 *
 * Returns:
 *   Nothing.
 */
static void
get_sfn_ext(const char *filename,
            char *ext) {

    const char *p;
    int pad_amount = 3;

    p = strrchr(filename, '.');
    if (p && *++p) {
        size_t l = strlen(p);

        /* Limit to 3 characters at maximum. */
        if (l > 3)
            l = 3;

        make_upper(ext, p, l);

        /* Adjust the padding. */
        pad_amount -= (int)l;
    }

    if (pad_amount)
        memset(ext + 3 - pad_amount, ' ', pad_amount);
}

/*
 * Converts a filename to a short filename (8.3) format.
 *
 * Parameters:
 *   filename [in]
 *     A pointer to the filename.
 *   sfn [out]
 *     A pointer to the short filename structure.
 *
 * Remarks:
 *   The function sets the `name', `ext', and `full' members of the short
 *   filename structure.
 *
 * Returns:
 *   Nothing.
 */
void
fat12_get_sfn(const char *filename,
              struct fat12_sfn *sfn) {

    get_sfn_name(filename, sfn->name_u.sep.name);
    get_sfn_ext(filename, sfn->name_u.sep.ext);

    fat12_sfn_to_full(sfn->name_u.full_nnul, sfn->full);
}
