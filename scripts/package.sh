#!/bin/sh
#
# Author: Jelle Geerts
#
# Usage of the works is permitted provided that this instrument is
# retained with the works, so that any entity that uses the works is
# notified of this instrument.
#
# DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.

set -e

echo Checklist:
echo "* Compile a release build."
echo "* Update the version number in the output of \`--version'."
echo "* Update the release year in the output of \`--version'."
echo "* Update the change log (version number, release date, and changes)."
echo "* Update the readme (and any related wiki pages)."
echo Press the RETURN key to continue ...
read ignore

echo Please specify the version of this release:
read ver

proj_name=fat_imgen
package_str="$proj_name-$ver"
archive_name="$package_str-OS_HERE-ARCH_HERE"
bin_glob=fat_imgen*
dir_rls=_build/rls
dir_pkg="$package_str"

# Platform detection.
case "$(uname)" in
    MINGW*|CYGWIN*)
        zip=yes
    ;;
    *)
        zip=no
    ;;
esac

count=$(find $bin_glob | wc -l | tr -d ' ')
test $count -gt 1 && echo "*** ERROR: Only one file should match the globbing pattern \`$bin_glob'." && false

mkdir -p "$dir_rls/$dir_pkg"

cp $bin_glob LICENSE.txt CHANGES.txt README.txt "$dir_rls/$dir_pkg"

cd "$dir_rls"
if [ "$zip" = "yes" ]; then
    archive="$archive_name.zip"
    zip -9rq "$archive" "$dir_pkg"
else
    archive="$archive_name.tar"
    tar cf "$archive" "$dir_pkg"
    bzip2 -9 "$archive"
    archive="$archive.bz2"
fi
cd "$OLDPWD"

mv "$dir_rls/$archive" .

echo "Done. The package file is \`$archive'."
