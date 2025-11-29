# Author: Jelle Geerts
#
# Usage of the works is permitted provided that this instrument is
# retained with the works, so that any entity that uses the works is
# notified of this instrument.
#
# DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.

# Common commands.
ECHO			= echo
GREP			= grep

# Ensure the built-in version of mkdir (if any) is *not* used.
# Needed on Win32.
MKDIR			= "$(shell which mkdir)" -p

RM_DIRTREE		= rm -rf

# Macros.
define MKDIR_IF_NOT_EXIST
 $(shell [ ! -d $(1) ] && $(MKDIR) $(1))
endef

define RM_DIRTREE_IF_EXIST
 $(shell ([ -d $(1) ] && $(RM_DIRTREE) $(1)) || true)
endef
