/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12/fat12.h"
#include "fat12/fat12_sfn.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

#define IMAGE_SIZE              1474560
#define IMAGE_FREE_SPACE        0x163E00

/* TODO: For niceness, instead of bailing out automatically when assert() fails, manually check, then 'goto cleanup;' if the check failed.
 * Make a wrapper around assert() that prints to stderr when an assertion fails, and optionally an error message.
 * E.g. assertwrapper(1 == 0, "bla") should print to stderr that "1 == 0" failed, and also print "bla" to stderr */

static int
test_getset_cluster(void) {

    void *image = 0;
    uint16_t index = 0x2AA;

    image = calloc(IMAGE_SIZE, 1);
    if (!image)
        return 0;

    /* Test setting an even cluster. */
    fat12_set_cluster(image, 4, index);
    assert(fat12_get_cluster(image, 4) == index);

    /* Test setting an odd cluster. */
    fat12_set_cluster(image, 5, index);
    assert(fat12_get_cluster(image, 5) == index);

    /* Test setting the same odd cluster again, but now with less bits set (to
     * test if the old value is correctly zeroed). */
    index = 0x2A9;
    fat12_set_cluster(image, 4, index);
    assert(fat12_get_cluster(image, 4) == index);

    /* Test setting the same odd cluster again, but now with less bits set (to
     * test if the old value is correctly zeroed). */
    fat12_set_cluster(image, 5, index);
    assert(fat12_get_cluster(image, 5) == index);

    free(image);
    return 1;
}

int
main(int argc,
     char **argv) {

    int rval = 1;
    char *image = 0;
    size_t file_size, gran;
    (void)argv;

    if (argc < 2) {
        fprintf(stderr, "No filename specified.\n");
        goto cleanup;
    }

    if (!test_getset_cluster())
        goto cleanup;

    /* Create an image. */
    image = calloc(IMAGE_SIZE, 1);
    if (!image)
        goto cleanup;

    /* Check structure sizes. */
    assert(sizeof(struct fat12_vbr) == 512);
    assert(sizeof(struct fat12_bpb) == 25);
    assert(sizeof(struct fat12_fs_info) == 26);
    assert(sizeof(struct fat12_attrib) == 1);
    assert(sizeof(struct fat12_dos_time) == 2);
    assert(sizeof(struct fat12_dos_date) == 2);
    assert(sizeof(struct fat12_dir_ent) == 32);
    assert(sizeof(struct fat12_sfn) == 24);

    /* Check constants. */
    assert(FAT12_SFN_SIZEOF_FULL == 13);

    /* Now check if fat_get_free_space() returns the correct value. */
    assert(fat12_get_free_space(image) == IMAGE_FREE_SPACE);

    /* Then insert a file. */
    assert(fat12_file_insert(image, IMAGE_SIZE, argv[1], 0, 0));

    /*
     * Check again if fat12_get_free_space() returns the correct value.
     */

    file_size = *(uint32_t *)(image + 0x261C);

    /* Granularity. */
    gran = file_size % 512;
    if (gran)
        gran = 512 - gran;

    assert(fat12_get_free_space(image) == IMAGE_FREE_SPACE - file_size - gran);

    rval = 0;
    /* FALLTHROUGH */
cleanup:
    if (image)
        free(image);
    return rval;
}
