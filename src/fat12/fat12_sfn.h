/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#ifndef FAT12_SFN_H
#define FAT12_SFN_H

#define FAT12_SFN_SIZEOF_FULL (sizeof(((struct fat12_sfn *)0)->full))

/* Short filename (also called 8.3 filename).
 * NOTE: This structure does not represent any official FAT12 structure. */
struct fat12_sfn {
    /* Name and extension (not null-terminated). */
    union {
        struct {
            char name[8];
            char ext[3];
        } sep;
        char full_nnul[11]; /* 'nnul' means 'not null' */
    } name_u;

    /* Name and extension (null-terminated), with a dot preceding the extension. */
    char full[13];
};

#endif
