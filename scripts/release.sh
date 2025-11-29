#!/bin/sh
#
# Author: Jelle Geerts
#
# Usage of the works is permitted provided that this instrument is
# retained with the works, so that any entity that uses the works is
# notified of this instrument.
#
# DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.

echo Checklist:
echo \* Are old object files \(compiled with debug flags\) removed?
echo Press the RETURN key to continue...
read ignore

RELEASE=yes make $*
