/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12/fat12.h"
#include "fat12/fat12_defaults.h"
#include "fat12/fat12_sfn.h"
#include "strip_path_and_ext.h"
#include "arg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <assert.h>

#define AUTHOR                  "Jelle Geerts"
#define PROGRAM_NAME            "fat_imgen"
#define PROGRAM_VERSION         "2.2.4"
#define SEND_BUGS_TO            "jellegeerts@gmail.com"
#define HOMEPAGE                "http://purl.org/net/fat_imgen"
#define BUILD_YEAR              2012

#define IMAGE_SIZE              1474560
#define DEFAULT_BOOT_SECT_SIZE  sizeof(struct fat12_vbr)
#define DEFAULT_BOOT_SECT_NAME  "bootsect.bin"

#define GETOPT(name, mandatory) \
MACRO_BEGIN \
    opt = getopt(name, mandatory); \
    if (!opt) \
        return 1; \
MACRO_END

#define MISSING_OPTION_ARG(name) \
    error("Missing argument to option `%s'.\n", name)

static const char *program_name;

/* Used to check if the main operation mode option was specified. */
static int mode_set = 0;

static struct arg_option arg_list[] = {
    { "--help", 0, 0, 0 },      /* usage info */
    { "--version", 0, 0, 0 },   /* version info */

    /* '-c' (create) main operation mode */
    { "-c", 0, 0, 0 },          /* create image */

    /* '-m' (modify) main operation mode */
    { "-m", 0, 0, 0 },          /* modify image */

    /* '-e' (extract) main operation mode */
    { "-e", 0, 0, 0 },          /* extract files from an image */
    { "-x", 1, 0, 0 },          /* file to extract */

    /* '-b' (boot sector) main operation mode */
    { "-b", 0, 0, 0 },          /* create a standard boot sector */

    /* options shared by multiple main operation modes */
    { "-f", 1, 0, 0 },          /* image file */
    { "-s", 1, 0, 0 },          /* boot sector file */
    { "-i", 1, 0, 0 },          /* file to insert */
    { "-o", 1, 0, 0 },          /* output file (e.g. extracted file or boot sector) */
    { "-n", 1, 0, 0 },          /* destination filename of the inserted file */

    /* generic modifiers */
    { "-F", 0, 0, 0 },          /* overwrite output file */
    { "-g", 0, 0, 0 },          /* overwrite file on image */

    { 0, 0, 0, 0 }
};

static void
usage(int err) {

    FILE *fp = err ? stderr : stdout;

    fprintf(fp, "\
This program can be used to work with FAT12 floppy images.\n\
\n\
Usage: %s -c [-F] -f IMG-FILE [-i FILE [-n FILENAME] [-g]] [-s FILE]\n\
  or:  %s -m -f IMG-FILE -s FILE\n\
  or:  %s -m -f IMG-FILE -i FILE [-n FILENAME] [-g]\n\
  or:  %s -m -f IMG-FILE -i FILE [-n FILENAME] [-g] -s FILE\n\
  or:  %s -e [-F] -f IMG-FILE\n\
  or:  %s -e [-F] -f IMG-FILE [-o FILE] -x FILE\n\
  or:  %s -b [-F] [-o FILE]\n\
\n\
", program_name, program_name, program_name, program_name, program_name,
    program_name, program_name);
    fprintf(fp, "\
Main operation mode:\n\
  -c                      Create an image.\n\
  -m                      Modify an image.\n\
  -e                      Extract files from an image.\n\
  -b                      Create a standard FAT12 boot sector.\n\
                          (Without -o, defaults to `bootsect.bin'.)\n\
\n\
Generic modifiers:\n\
  -F                      Overwrite the output file (e.g. image, boot sector).\n\
  -g                      Used with -i. Overwrite the file on the image.\n\
\n\
");
    fprintf(fp, "\
File selection:\n\
  -f IMG-FILE             Use IMG-FILE as the image file.\n\
  -s FILE                 Use FILE as boot sector in the image.\n\
  -i FILE                 Insert FILE into the image.\n\
  -n FILENAME             Use FILENAME as the filename of the inserted file.\n\
  -x FILE                 Extract FILE from the image.\n\
  -o FILE                 Write output to FILE.\n\
\n\
");
    fprintf(fp, "\
Informative output:\n\
  --help                  Display this information.\n\
  --version               Display version information.\n\
\n\
Report bugs to <%s>.\n\
%s homepage:\n\
<%s>.\n\
", SEND_BUGS_TO, PROGRAM_NAME, HOMEPAGE);
}

static void
version(void) {

    printf("\
%s %s\n\
Copyright (C) %d %s\n", PROGRAM_NAME, PROGRAM_VERSION, BUILD_YEAR, AUTHOR);
}

/*
 * Prints an error message (starting with the program's name) to the standard
 * error stream.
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
static void
error(const char *fmt,
      ...) {

    va_list vl;

    va_start(vl, fmt);
    fprintf(stderr, "%s: ", program_name);
    vfprintf(stderr, fmt, vl);
    va_end(vl);
}

/*
 * Retrieves an option from the argument list.
 *
 * Parameters:
 *   name [in]
 *     The name of the option.
 *   mandatory [in]
 *     Set to 1 if the option is mandatory, or set to 0 if it isn't.
 *
 * Remarks:
 *   The function will automatically give an error message that the mandatory
 *   option is missing if such an option was specified.
 *
 *   The function will also give an error message if the option needs an
 *   argument and it was not specified.
 *
 * Returns:
 *   A pointer to the option on success, a null pointer on failure.
 */
static struct arg_option *
getopt(const char *name,
       int mandatory) {

    struct arg_option *opt;

    opt = arg_getopt(arg_list, name);
    assert(opt);

    if (mandatory && !opt->set) {
        error("Missing mandatory option `%s'.\n", name);
        return 0;
    } else if (opt->set && opt->need_arg && !opt->arg) {
        MISSING_OPTION_ARG(name);
        return 0;
    }

    return opt;
}

/*
 * Retrieves the size of a file.
 *
 * Parameters:
 *   fp [in]
 *     Pointer to the FILE object to get the size of.
 *
 * Returns:
 *   The file's size on success or -1L on failure.
 */
static long
file_size(FILE *fp) {

    fpos_t pos;
    long int fsize;

    if (fgetpos(fp, &pos))
        return 0;

    if (fseek(fp, 0, SEEK_END))
        return 0;

    fsize = ftell(fp);

    if (fsetpos(fp, &pos))
        return 0;

    return fsize < 0 ? -1L : fsize;
}

/*
 * Reads a file and optionally retrieves its size.
 *
 * Parameters:
 *   filename [in]
 *     The filename.
 *   buf [out]
 *     A pointer to the file's data.
 *   size [out]
 *     A pointer to a variable that will receive the file's size.
 *     If this is a null pointer, the file's size will not be retrieved.
 *
 * Remarks:
 *   A block of memory is automatically allocated for the file's data.
 *   This block of memory needs to be manually freed using free().
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
static int
file_read(const char *filename,
          void **buf,
          size_t *size) {

    int rval = 0;
    long fsize;
    FILE *fp = 0;

    fp = fopen(filename, "rb");
    if (!fp) {
        error("Couldn't open file `%s' for reading.\n", filename);
        goto error;
    }

    fsize = file_size(fp);
    if (fsize < 0) {
        error("Couldn't get the size of file `%s'.\n", filename);
        goto error;
    }

    /* Store the file's size if requested to do so. */
    if (size)
        *size = fsize;

    *buf = malloc(fsize);
    if (!*buf) {
        error("Failed allocating %u bytes.\n", fsize);
        goto error;
    }

    if ((signed)fread(*buf, 1, fsize, fp) != fsize) {
        error("Couldn't read from file `%s'.\n", filename);
        goto error;
    }

    rval = 1;
    goto cleanup;

error:
    if (*buf)
        free(*buf);
    /* FALLTHROUGH */
cleanup:
    if (fp)
        fclose(fp);
    return rval;
}

/*
 * Creates a standard FAT12 boot sector.
 *
 * Parameters:
 *   bs [in]
 *     A pointer to the start of the boot sector. At least
 *     DEFAULT_BOOT_SECT_SIZE bytes should be writable at the location.
 *
 * Returns:
 *   Nothing.
 */
static void
boot_sector_create(struct fat12_vbr *bs) {

    memset(bs, 0, DEFAULT_BOOT_SECT_SIZE);
    fat12_create_floppy_vbr(bs);

    /* TODO: Insert i386 boot code which just prints 'Invalid system disk', since
     * some BIOSes just load the boot code of a floppy disk regardless of the
     * boot signature. Also correct the jump offset in the first bytes of the
     * boot sector. */
    /* TODO: If that todo item is done, also make sure the proper boot signature (0x55 0xAA)
     * is written. */

    /* Explicitly invalidate the boot signature. */
    bs->magic[0] = 0xFF;
    bs->magic[1] = 0xFF;
}

/*
 * Writes a standard boot sector to a file.
 *
 * Parameters:
 *   filename [in]
 *     The filename to use for the boot sector file.
 *   overwrite [in]
 *     Whether to overwrite the output file if one already exists.
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
static int
boot_sector_write(const char *filename,
                  int overwrite) {

    int rval = 0;
    FILE *fp = 0;
    struct fat12_vbr *bs = 0;

    if (!overwrite) {
        fp = fopen(filename, "r");
        if (fp) {
            error("Boot sector file `%s' already exists.\n", filename);
            goto cleanup;
        }
    }

    bs = malloc(sizeof(struct fat12_vbr));
    boot_sector_create(bs);

    fp = fopen(filename, "wb");
    if (!fp) {
        error("Couldn't open boot sector file `%s' for writing.\n", filename);
        goto cleanup;
    }

    if (fwrite(bs, 1, DEFAULT_BOOT_SECT_SIZE, fp) != DEFAULT_BOOT_SECT_SIZE) {
        error("Error while writing to `%s'.\n", filename);
        goto cleanup;
    }

    rval = 1;
    /* FALLTHROUGH */

cleanup:
    if (fp)
        fclose(fp);
    return rval;
}

/*
 * Reads at least DEFAULT_BOOT_SECT_SIZE bytes from a file and writes them to
 * a buffer.
 *
 * Parameters:
 *   filename [in]
 *     The filename of the file to read from.
 *   buf [out]
 *     Pointer to assign the allocated memory to.
 *
 * Remarks:
 *   The memory needed is automatically allocated.
 *   This block of memory needs to be manually freed using free().
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
static int
boot_sector_read(const char *filename,
                 void **buf) {

    size_t size;

    /* Optimistically read the file without checking its size beforehand. */
    if (!file_read(filename, buf, &size))
        return 0;

    /* Bail out if the boot sector isn't large enough. */
    if (size < DEFAULT_BOOT_SECT_SIZE) {
        error("The boot sector file is too small, minimum size is %d bytes.\n",
              DEFAULT_BOOT_SECT_SIZE);
        return 0;
    }

    return 1;
}

/*
 * Sets the first two FAT entries to the proper values.
 *
 * Parameters:
 *   image [out]
 *     A pointer to the start of the image data.
 *
 * Remarks:
 *   To set the first entry in the FAT, the media ID in the BPB is used.
 *
 * Returns:
 *   Nothing.
 */
static void
img_set_first_fat_entries(void *image) {

    unsigned char media_id;

    /* Initialize the first two FAT entries. These are reserved. The first byte
     * in the first entry is set to the media descriptor field found in the
     * BPB. The other bits are all set to 1. */
    media_id = ((struct fat12_vbr *)image)->bpb.media_id;
    if (media_id != 0xF0 && media_id < 0xF8)
        error("Warning: media ID in BPB invalid (FAT entry 0 is 'OR'ed with it).\n");
    fat12_set_cluster(image, 0, 0xF00 | media_id);
    fat12_set_cluster(image, 1, 0xFFF);
}

/*
 * Reads an image file.
 *
 * Parameters
 *   img_filename [in]
 *     The filename of the file to read from.
 *   buf [in]
 *     Pointer to assign the allocated memory to.
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
static int
img_read(const char *img_filename,
         void **buf) {

    if (!file_read(img_filename, buf, 0)) {
        error("Couldn't read the image file `%s'.\n", img_filename);
        return 0;
    }

    return 1;
}

/*
 * Creates an image file and writes the data to it.
 *
 * Parameters:
 *   image [in]
 *     A pointer to the start of the image data.
 *   filename [in]
 *     The filename to use for the image file.
 *   overwrite [in]
 *     Whether to overwrite the output file if one already exists.
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
static int
img_write(void *image,
          const char *filename,
          int overwrite) {

    int rval = 0;
    FILE *fp = 0;
    size_t size = IMAGE_SIZE;

    if (!overwrite) {
        fp = fopen(filename, "r");
        if (fp) {
            error("Image file `%s' already exists.\n", filename);
            goto cleanup;
        }
    }

    fp = fopen(filename, "wb");
    if (!fp) {
        error("Couldn't open image file `%s' for writing.\n", filename);
        goto cleanup;
    }

    if (fwrite(image, 1, size, fp) != size) {
        error("Error while writing to image file `%s'.\n", filename);
        goto cleanup;
    }

    rval = 1;
    /* FALLTHROUGH */

cleanup:
    if (fp)
        fclose(fp);
    return rval;
}

/*
 * Creates a floppy image.
 *
 * Parameters:
 *   img_filename [in]
 *     The output image file.
 *   bsect_filename [in]
 *     The name of the file to use as the boot sector. If this parameter is a
 *     null pointer, a boot sector for a 1440 KiB floppy will be created.
 *   filename [in]
 *     The name of the file to copy onto the image. If this parameter is a null
 *     pointer, no file will be copied onto the image.
 *   dst_filename [in]
 *     The destination filename used when inserting the file onto the image.
 *     If the parameter is a null pointer, then the `filename' parameter will
 *     be used instead. This parameter remains unused if `filename' is a null
 *     pointer.
 *   overwrite [in]
 *     Whether to overwrite the output file if one already exists.
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
static int
img_create(const char *img_filename,
           const char *bsect_filename,
           const char *filename,
           const char *dst_filename,
           int overwrite) {

    int rval = 0;
    void *image = 0;
    void *boot_sector = 0;

    /* Fill the image with zeroes. */
    image = calloc(IMAGE_SIZE, 1);
    if (!image)
        goto out_of_mem;

    /* Read the boot sector. */
    if (bsect_filename) {
        if (!boot_sector_read(bsect_filename, &boot_sector)) {
            error("Couldn't read boot sector file `%s'.\n", bsect_filename);
            goto cleanup;
        }

        /* Copy the boot sector onto the image. */
        memcpy(image, boot_sector, DEFAULT_BOOT_SECT_SIZE);
    } else { /* Or, create one... */
        boot_sector_create(image);
    }

    img_set_first_fat_entries(image);

    /* Copy the file onto the image. */
    if (filename) {
        if (!fat12_file_insert(image, IMAGE_SIZE, filename, dst_filename, 0)) {
            error("Couldn't copy file `%s' onto the image.\n", filename);
            goto cleanup;
        }
    }

    if (!img_write(image, img_filename, overwrite))
        goto cleanup;

    rval = 1;
    goto cleanup;

out_of_mem:
    error("Fatal error: out of memory.\n");
    /* FALLTHROUGH */
cleanup:
    if (boot_sector)
        free(boot_sector);
    if (image)
        free(image);
    return rval;
}

/*
 * Modifies a floppy image.
 *
 * Parameters:
 *   img_filename [in]
 *     The output image file.
 *   bsect_filename [in]
 *     The name of the file to use as the boot sector. If this parameter is a
 *     null pointer, the existing boot sector will not be modified.
 *   filename [in]
 *     The name of the file to copy onto the image. If this parameter is a null
 *     pointer, no file will be copied onto the image.
 *   dst_filename [in]
 *     The destination filename used when inserting the file onto the image.
 *     If the parameter is a null pointer, then the `filename' parameter will
 *     be used instead. This parameter remains unused if `filename' is a null
 *     pointer.
 *   overwrite [in]
 *     Overwrite the file if it already exists on the image.
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
static int
img_modify(const char *img_filename,
           const char *bsect_filename,
           const char *filename,
           const char *dst_filename,
           int overwrite) {

    int rval = 0;
    void *image = 0;
    void *boot_sector = 0;

    if (!img_read(img_filename, &image))
        goto cleanup;

    /* Read the boot sector if one is specified. */
    if (bsect_filename) {
        if (!boot_sector_read(bsect_filename, &boot_sector)) {
            error("Couldn't read boot sector file `%s'.\n", bsect_filename);
            goto cleanup;
        }

        /* Copy the boot sector onto the image. */
        memcpy(image, boot_sector, DEFAULT_BOOT_SECT_SIZE);

        /* Reset the first FAT entries because the media ID in the BPB may have
         * changed. */
        img_set_first_fat_entries(image);
    }

    /* Copy the file onto the image if one is specified. */
    if (filename) {
        if (!fat12_file_insert(image, IMAGE_SIZE, filename, dst_filename,
                               overwrite)) {
            error("Couldn't copy file `%s' onto the image.\n", filename);
            goto cleanup;
        }
    }

    if (!img_write(image, img_filename, 1))
        goto cleanup;

    rval = 1;
    /* FALLTHROUGH */

cleanup:
    if (boot_sector)
        free(boot_sector);
    if (image)
        free(image);
    return rval;
}

/*
 * Extracts a file from a floppy image.
 *
 * Parameters:
 *   img_filename [in]
 *     The image filename.
 *   filename [in]
 *     The name of the file to extract from the image.
 *   out_filename [in]
 *     The name of the output file to write the extracted file to. If this
 *     parameter is a null pointer, the basename of the `filename' parameter
 *     will be used as the output filename.
 *   overwrite [in]
 *     Whether to overwrite the output file if one already exists.
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
static int
img_extract(const char *img_filename,
            const char *filename,
            const char *out_filename,
            int overwrite) {

    int rval = 0;
    void *image = 0;

    /* XXX: once directories are supported, and if `out_filename' is a null
     * pointer, use the basename of `filename' instead of simplying using `filename' */
    if (!out_filename)
        out_filename = filename;

    if (!overwrite) {
        FILE *fp;

        fp = fopen(out_filename, "r");
        if (fp) {
            fclose(fp);
            fp = 0;
            error("Output file `%s' already exists.\n", out_filename);
            goto cleanup;
        }
    }

    if (!img_read(img_filename, &image))
        goto cleanup;

    if (!fat12_file_extract(image, filename, out_filename)) {
        error("Couldn't extract file `%s' from image `%s'.\n", filename,
              img_filename);
        goto cleanup;
    }

    rval = 1;
    /* FALLTHROUGH */

cleanup:
    if (image)
        free(image);
    return rval;
}

/*
 * Extract all contents of a floppy image to the current directory.
 *
 * Parameters:
 *   img_filename [in]
 *     The image filename.
 *   overwrite [in]
 *     Whether to overwrite the output file if one already exists.
 *
 * Remarks:
 *   When `overwrite' is set to nonzero, and an output file already exists,
 *   the function will emit a warning but continue the operation. If a file
 *   is not extracted because either an error occurs or the output file
 *   already exists, the function will fail.
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
static int
img_extract_all(const char *img_filename,
                int overwrite) {

    int rval = 0;
    char *image = 0;
    int i;

    if (!img_read(img_filename, (void *)&image))
        goto cleanup;

    rval = 1;
    for (i = 0; i < FAT12_DEF_NUM_ROOT_DIR_ENTS; ++i) {
        struct fat12_dir_ent *e;
        char filename[FAT12_SFN_SIZEOF_FULL];
        e = (struct fat12_dir_ent *)&image[0x2600 +
                                           (i * sizeof(struct fat12_dir_ent))];

        /* Skip free entries. */
        if (fat12_is_free_dir_ent(e))
            continue;
        /* Skip volume label. Skip directories. */
        if (e->attrib.volume_label || e->attrib.directory)
            continue;

        /* Convert the short filename to the full filename. */
        fat12_sfn_to_full(e->name_u.full, filename);

        if (!overwrite) {
            FILE *fp;

            fp = fopen(filename, "r");
            if (fp) {
                /* File already exists. Warn, but continue. */
                fclose(fp);
                fp = 0;
                rval = 0;
                error("Output file `%s' already exists.\n", filename);
                continue;
            }
        }

        if (!fat12_file_extract(image, filename, filename)) {
            /* Extraction failed. Warn, but continue. */
            rval = 0;
            error("Couldn't extract file `%s' from image `%s'.\n", filename,
                  img_filename);
        }
    }

    /* FALLTHROUGH */

cleanup:
    if (image)
        free(image);
    return rval;
}

/*
 * Check whether the main operation mode has already been set. If it has
 * already been set, an error will be output to the standard error stream and
 * the function will fail.
 *
 * Parameters:
 *   value [in]
 *     A zero or nonzero value indicating whether a mode has been set.
 *
 * Returns:
 *   A value of 1 on success, 0 on failure.
 */
static int
mode_check(int value) {

    if (!value)
        return 1;

    if (mode_set) {
        error("You may not specify more than one of the `-cmeb' options.\n"
              "Try `%s --help' for more information.\n", program_name);
        return 0;
    }

    mode_set = value;
    return 1;
}

int
main(int argc,
     char **argv) {

    struct arg_option *opt;
    int create_set, modify_set, extract_set, bsect_set;
    const char *img_filename = 0;
    const char *insert_filename = 0; /* The file to copy onto the image. */
    const char *boot_sect_filename = 0; /* The boot sector to use for the image. */
    int overwrite_output = 0; /* Whether to overwrite the output file. */
    int overwrite_file_on_image = 0;

    program_name = strip_path_and_ext(argv[0]);

    /* Parse command-line arguments. */
    arg_parse(arg_list, argc, argv);

    /* Check for `--help' and `--version'. If one of those is seen, other
     * options and arguments shall be ignored. */
    if (arg_isset(arg_list, "--help")) {
        usage(0);
        return 0;
    } else if (arg_isset(arg_list, "--version")) {
        version();
        return 0;
    }

    /* Check the generic modifier options. */
    if (arg_isset(arg_list, "-F"))
        overwrite_output = 1;
    if (arg_isset(arg_list, "-g"))
        overwrite_file_on_image = 1;

    /*
     * Check for the main operation mode option.
     */

    create_set = arg_isset(arg_list, "-c");
    if (!mode_check(create_set))
        return 1;
    modify_set = arg_isset(arg_list, "-m");
    if (!mode_check(modify_set))
        return 1;
    extract_set = arg_isset(arg_list, "-e");
    if (!mode_check(extract_set))
        return 1;
    bsect_set = arg_isset(arg_list, "-b");
    if (!mode_check(bsect_set))
        return 1;

    if (!mode_set) {
        error("You must specify one of the main operation mode options (e.g. `-c').\n"
              "Try `%s --help' for more information.\n", program_name);
        return 1;
    }

    if (create_set) {
        const char *dst_filename;

        /*
         * Retrieve the option-arguments and create the image.
         */

        GETOPT("-f", 1);
        img_filename = opt->arg;

        GETOPT("-s", 0);
        boot_sect_filename = opt->arg;

        GETOPT("-i", 0);
        insert_filename = opt->arg;

        GETOPT("-n", 0);
        dst_filename = opt->arg;

        /* Create the image. An empty image is created if no boot sector or
         * file was specified. */
        if (!img_create(img_filename, boot_sect_filename, insert_filename,
                        dst_filename, overwrite_output)) {
            error("Couldn't create the image `%s'.\n", img_filename);
            return 1;
        }
    } else if (modify_set) {
        const char *dst_filename;

        /*
         * Retrieve the option-arguments and modify the image.
         */

        GETOPT("-f", 1);
        img_filename = opt->arg;

        GETOPT("-s", 0);
        boot_sect_filename = opt->arg;

        GETOPT("-i", 0);
        insert_filename = opt->arg;

        GETOPT("-n", 0);
        dst_filename = opt->arg;

        if (!boot_sect_filename && !insert_filename) {
            error("You must specify either the `-s' or `-i' option.\n");
            return 1;
        }

        if (!img_modify(img_filename, boot_sect_filename, insert_filename,
                        dst_filename, overwrite_file_on_image)) {
            error("Couldn't modify the image `%s'.\n", img_filename);
            return 1;
        }
    } else if (extract_set) {
        const char *extract_filename = 0;
        const char *out_filename = 0;

        /*
         * Retrieve the option-arguments and extract the file from the image.
         */

        GETOPT("-f", 1);
        img_filename = opt->arg;

        GETOPT("-x", 0);
        extract_filename = opt->arg;

        GETOPT("-o", 0);
        out_filename = opt->arg;

        if (!extract_filename && !out_filename) {
            /* Extract all mode. */
            return !img_extract_all(img_filename, overwrite_output);
        }

        if (!extract_filename) {
            error("Missing mandatory option `-x'.\n");
            return 1;
        }

        if (!img_extract(img_filename, extract_filename, out_filename,
                         overwrite_output)) {
            /* Don't output the error here, img_extract() takes care of that.
             * error("Couldn't extract file `%s' from image `%s'.\n",
             *       extract_filename, img_filename); */
            return 1;
        }
    } else if (bsect_set) {
        const char *filename = 0;

        /*
         * Retrieve the option-arguments and create the boot sector.
         */

        GETOPT("-o", 0);
        filename = opt->arg ? opt->arg : DEFAULT_BOOT_SECT_NAME;

        if (!boot_sector_write(filename, overwrite_output)) {
            error("Couldn't create the boot sector `%s'.\n", filename);
            return 1;
        }
    }

    return 0;
}
