/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#ifndef ARG_H
#define ARG_H

struct arg_option {
    /* Name of the argument.
     * E.g.: `-s' or `--standard'. */
    const char *name;

    /* Set to 1 if the option needs an argument.
     * E.g.: `-s=ARGUMENT' or `-s ARGUMENT'. */
    int need_arg;

    /*
     * End of user data.
     */

    /* Set to 1 if the argument was found, 0 otherwise. */
    int set;

    /* Pointer to the option's argument, if found.
     * Otherwise, it will be set to a null pointer. */
    char *arg;
};

struct arg_option *arg_getopt(struct arg_option *, const char *);
int arg_isset(struct arg_option *, const char *);
void arg_parse(struct arg_option *, int, char **);

#endif /* ARG_H */
