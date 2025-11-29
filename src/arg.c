/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

/* TODO:
 * 1) Add documentation.
 * 2) Support short/long options in an easy way instead of having to define
 *    them both in the option list.
 * 3) Document the fact that option.arg will always be initialized to NULL by
 *    arg_parse().
 * 4) At least the 'name' member of the last element in the arg_option array must
 *    be set to a null pointer, otherwise arg_parse() will access outside of the
 *    array's bounds.
 */

#include "arg.h"
#include <string.h>
#include <assert.h>

void
arg_parse(struct arg_option *list,
          int argc,
          char **argv) {

    int i, j;

    for (i = 0; list[i].name; ++i) {
        list[i].set = 0;
        list[i].arg = 0;

        for (j = 1; j < argc; ++j) {
            if (strcmp(list[i].name, argv[j]) == 0) {
                list[i].set = 1;

                /* Ignore option-arguments that start with `-' since those are
                 * interpreted as an option instead of an option-argument. */
                if (list[i].need_arg && j + 1 < argc && argv[j + 1][0] != '-')
                    list[i].arg = argv[j + 1];

                continue;
            }
        }
    }
}

struct arg_option *
arg_getopt(struct arg_option *list,
           const char *name) {

    int i;

    for (i = 0; list[i].name; ++i)
        if (strcmp(list[i].name, name) == 0)
            return &list[i];

    return 0;
}

int
arg_isset(struct arg_option *list,
          const char *name) {

    struct arg_option *opt;

    opt = arg_getopt(list, name);
    assert(opt && "option not found in list");

    return opt->set;
}

#ifdef TEST
#include <stdio.h>
#include <assert.h>

static struct arg_option option_list[] = {
    { "-c", 1, 0, 0 },
    { "--boot_sector", 1, 0, 0 },
    { "--create_bpb", 0, 0, 0 },
    { 0, 0, 0, 0 }
};

static void
dump(void) {

    int i;

    for (i = 0; option_list[i].name; ++i) {
        printf("name     = [%s]\n"
               "need_arg = [%d]\n"
               "set      = [%d]\n"
               "arg      = [%s]\n"
               "--\n", option_list[i].name, option_list[i].need_arg,
               option_list[i].set, option_list[i].arg);
    }
}

int
check(struct arg_option *arg,
      int set) {

    if (!arg) {
        printf("couldn't find argument\n");
        return 0;
    }

    assert(arg->set == set);
    return 1;
}

int
main(void) {

    struct arg_option *arg;
    int argc;
    char *argv[] = {
        "",
        "-c", "c_arg",
        "--boot_sector", "boot_sector_arg",
        "--create_bpb"
    };

    argc = sizeof(argv)/sizeof(*argv);

    arg_parse(option_list, argc, argv);
    dump();

    arg = arg_getopt(option_list, "-c");
    if (!check(arg, 1))
        return 1;

    arg = arg_getopt(option_list, "--boot_sector");
    if (!check(arg, 1))
        return 1;

    arg = arg_getopt(option_list, "--create_bpb");
    if (!check(arg, 1))
        return 1;

    printf("no errors detected\n");
    return 0;
}
#endif
