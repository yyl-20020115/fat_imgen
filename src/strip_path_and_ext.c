/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "strip_path_and_ext.h"
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
static int
cmpistr(const char *s1, const char *s2)
{
    int c1, c2;
    if (s1 == s2)
        return 0;
    while (c1 = tolower(*s1++), c2 = tolower(*s2++), c1 && c1 == c2)
        ;
    return c1-c2 < 0 ? -1 : c1-c2 > 0 ? 1 : 0;
}
#endif /* defined(_WIN32) */

char *
strip_path_and_ext(char *path)
{
    char *p = path;
    char *pos;

    /* Cut off the leading path. */
    pos = strrchr(path, '/');
    if (!pos)
        pos = strrchr(path, '\\');
    if (pos)
        p = ++pos;

    /* Transform possible "c:foo.exe" into "foo.exe". */
    if (p == path && p[0] && p[1] == ':')
        p += 2;

#ifdef _WIN32
    pos = strrchr(p, '.');
    if (pos && cmpistr(pos, ".exe") == 0)
        *pos = '\0';
#endif /* defined(_WIN32) */

    return p;
}
