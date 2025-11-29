# Author: Jelle Geerts
#
# Usage of the works is permitted provided that this instrument is
# retained with the works, so that any entity that uses the works is
# notified of this instrument.
#
# DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.

# TODO:
# 1) Object (and dependency *.d) files and binaries should be placed in
#    a separate `_build' directory.
# 2) Object files should be placed in their respective directories of origin.
#    E.g.: the file `fat12/find_file.c' shall be compiled into `_build/obj/fat12/find_file.o'
#          and not `_build/obj/find_file.o'.

.SUFFIXES:

.SILENT:

makefiles	+= make/generic.mk

build_dir	= _build
obj_dir		= $(build_dir)/obj
src_dir		= src
todolist_dirs	= $(src_dir) make scripts

target_bin	= fat_imgen$(bin_suffix)

test_bin	= $(build_dir)/tests$(bin_suffix)
test_obj	= $(obj_dir)/tests/tests.o $(filter-out %main.o,$(obj))

dirs		= $(src_dir) $(src_dir)/fat12
files		= $(foreach dir,$(dirs),$(wildcard $(dir)/*.c))
obj		= $(patsubst $(src_dir)/%.c,$(obj_dir)/%.o,$(files))

# These variables are set in other makefiles...
DEBUG_CFLAGS	?=
WARN_CFLAGS	?=

INC_CFLAGS	= -I$(src_dir)
CFLAGS		+= $(WARN_CFLAGS) $(DEBUG_CFLAGS) $(INC_CFLAGS)

VPATH		= $(CURDIR)

.PHONY: all
all: working $(target_bin) done

.PHONY: working
working:
	$(info Working...)

.PHONY: done
done:
	$(info Done)

.PHONY: clean
clean:
	$(eval $(call RM_DIRTREE_IF_EXIST,$(build_dir)))
	$(info Cleaned.)

.PHONY: todolist
todolist:
	-$(ECHO) Searching for to do items...; for i in $(todolist_dirs); do $(GREP) -EIinr "FIXME|TODO|XXX" $$i | $(GREP) -v "^scripts/tests.sh" | $(GREP) -v "\.svn\/"; done; $(ECHO) Done...

.PHONY: test
test: $(target_bin) $(test_bin)
	$(info $(shell scripts/tests.sh $(test_bin)))

$(test_bin): $(test_obj)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

$(target_bin): $(obj)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

$(obj_dir)/%.o: $(src_dir)/%.c $(makefiles)
	$(eval $(call MKDIR_IF_NOT_EXIST,$(dir $@)))
	$(CC) $(CFLAGS) -o $@ -c $<
# TODO: let GCC generate the dependency files

# TODO: include the dependency rules
#-include $(dep)
