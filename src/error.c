/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include <stdarg.h>
#include <stdio.h>
#include "error.h"

/*
 * Prints an error message to the standard error stream.
 *
 * Parameters:
 *   fmt [in]
 *     The format string containing the text to be written to `stderr'.
 *   ... [in]
 *     Depending on the string specified by `fmt', additional arguments may be
 *     expected.
 *
 * Remarks:
 *   See chapter "7.19.6 Formatted input/output functions" in the corresponding
 *   version of the C standard for more information regarding the format string
 *   and the optional additional arguments.
 *
 * Returns:
 *   Nothing.
 */
void
error(const char *fmt,
      ...) {

    va_list vl;

    va_start(vl, fmt);
    vfprintf(stderr, fmt, vl);
    va_end(vl);
}
