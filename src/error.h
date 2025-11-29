/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#ifndef ERROR_H
#define ERROR_H

#include "compiler_specific.h"
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FERROR(msg) FUNC_ERROR(__func__, __LINE__, msg)
#define FUNC_ERROR(func, line, msg) \
MACRO_BEGIN \
    fprintf(stderr, "%s:%d: ", func, line); \
    error msg; \
MACRO_END

void error(const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif
