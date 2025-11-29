# Author: Jelle Geerts
#
# Usage of the works is permitted provided that this instrument is
# retained with the works, so that any entity that uses the works is
# notified of this instrument.
#
# DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.

makefiles	= make/make_gcc.mk

# TODO: Use different object directories for every type of compilation.
#       That way, if the project was compiled for debugging purposes, but
#       is recompiled later for release purposes, it prevents accidentally
#       forgetting to run `make clean' to clear out the debug object files.
ifeq ($(RELEASE),yes)
	DEBUG_CFLAGS = -O3 -s -DNDEBUG
else
	DEBUG_CFLAGS = -ansi -O -g -DDEBUG
	# Using -ansi only for DEBUG builds because the file size increases in some cases.
endif

WARN_CFLAGS	= -Wall -Wextra -Werror -Wpointer-arith -Wcast-align \
-Wwrite-strings -Wmissing-prototypes -Wmissing-declarations -Wredundant-decls \
-Wnested-externs -Wstrict-prototypes -Wbad-function-cast -Wcast-qual \
-Wformat=2 -Wundef -pedantic -pedantic-errors -Wa,--fatal-warnings

include make/generic.mk
