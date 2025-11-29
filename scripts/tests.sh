#!/bin/sh
#
# Author: Jelle Geerts
#
# Usage of the works is permitted provided that this instrument is
# retained with the works, so that any entity that uses the works is
# notified of this instrument.
#
# DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.

# TODO: Test extracting a file from an image with a corrupt FAT (e.g. no EOC mark).

fat_imgen=$(pwd)/fat_imgen
datetime_stamp=$(date -u +%s)
testdir=/tmp/fat_imgen-$datetime_stamp
ctest_bin=$1

cleanup() {
    rm -rf $testdir
}

exit_fail() {
    cleanup
    exit 1
}

exit_success() {
    cleanup
    echo All tests succeeded.
    exit 0
}

test_failed() {
    echo "*** The following test failed:" >&2
    echo "*** $1" >&2
    echo $1 >&2
    exit_fail
}

get_md5sum() {
    md5sum $1 | cut -d " " -f 1
}

test_cmdline_syntax() {
    test="Command line syntax."

    $fat_imgen -c -m >/dev/null 2>&1 && test_failed "$test"

    $fat_imgen -c -f $testdir/img.img -s test_files/fake_boot_sector -i test_files/0 >/dev/null 2>&1 || test_failed "$test"

    # Test if the program will overwrite existing images without -F (it shouldn't).
    $fat_imgen -c -f $testdir/img.img -s test_files/fake_boot_sector -i test_files/0 >/dev/null 2>&1 && test_failed "$test"

    $fat_imgen -m -f $testdir/img.img -s test_files/fake_boot_sector -i test_files/1 >/dev/null 2>&1 || test_failed "$test"
}

test_ctests() {
    test -z $ctest_bin && test_failed "C tests, reason: no C test executable specified."
    $ctest_bin test_files/1 || test_failed "C tests."
}

test_boot_sector_creation() {
    $fat_imgen -b -o $testdir/generated_bsect
    sum=$(get_md5sum $testdir/generated_bsect)
    test "$sum" = "a6ea7faca6a9c6c92a68ca8d03ea8397" || test_failed "Boot sector creation (sum=[$sum])."
}

test_empty_image_creation() {
    test="Creation of an empty image."

    $fat_imgen -c -f $testdir/img.img -F || test_failed "$test"
    sum=$(get_md5sum $testdir/img.img)
    test "$sum" = "9b8f29b59bed919136f6eb2fc9aabb4a" || test_failed "$test (sum=[$sum])."
}

test_image_modification() {
    cat <<EOF >$testdir/test_bsect
a45ao3g5hg45o35gao3h8o459hf3j5og98a7h357ga7w8rfoja5g7oa5ago79hga5agohahg5o35fa8j75fa7ofr3ryo3ogyroyryqyjf4wj8oyago8hrgozwojfrowozjdrfwafo45owag35o4wo8j5fwa8j9589aoo8ag587ago7o7f5q275f2a4o78ago8ag5o8g5o78oja5fa78o789r8o4u984yrq8y43897ty309tyq340t7y90gfuer98gq347589043utf908reyt0q9847yt48932ut078934qytg8934utg897qyu598que5t743q98tru3q4098ry4we98tru4q089ty3q489t034ug98jtrg9i0qertyq394jt4eio0gq905utji9ewjg90ae4upioggoqeu5tiuq3849gj35gvbrispfosduiqaguq83g43g23047328ruayfh4fh3h0g0hag30h45gh03g0h9834089gh34a0h89g
EOF
    $fat_imgen -m -f $testdir/img.img -s $testdir/test_bsect >/dev/null 2>&1 || test_failed "Image modification."
    sum=$(md5sum $testdir/img.img | cut -d " " -f 1)
    test "$sum" = "b6a73a2bed5356dcdf260219b58db919" || test_failed "Image modification (sum=[$sum])."

    # Can't test file insertion, need to test that by extracting instead of
    # comparing checksums, because of the timestamps in the directory entries.
}

# If this test fails, it might indicate that insertion is not working, instead of extraction.
test_image_file_extraction() {
    # Create an image.
    $fat_imgen -c -f $testdir/img.img -s test_files/fake_boot_sector -F >/dev/null 2>&1 || test_failed "Image generation."
    sum=$(get_md5sum $testdir/img.img)
    test "$sum" = "797ff104b18e829003c1d417247a3bac" || test_failed "Image generation (sum=[$sum])."

    # Modify the image
    # (Insert a few files, to test if the same directory entry isn't falsely
    # recognized as empty. The checksums are verified later on.)
    $fat_imgen -m -f $testdir/img.img -i test_files/0 || test_failed "Image modification."
    $fat_imgen -m -f $testdir/img.img -i test_files/0 -g || test_failed "Image modification (failed to overwrite existing file)."
    $fat_imgen -m -f $testdir/img.img -i test_files/1 -n 2 || test_failed "Image modification."

    #
    # Extract the files from the image.
    #

    $fat_imgen -e -f $testdir/img.img -x 0 -o $testdir/0 || test_failed "File extraction."
    sum=$(get_md5sum $testdir/0)
    test "$sum" = "7215ee9c7d9dc229d2921a40e899ec5f" || test_failed "File extraction (sum=[$sum])."

    # Should fail, file '1' was named '2', so it shouldn't be possible to extract it using filename '1'.
    $fat_imgen -e -f $testdir/img.img -x 1 -o $testdir/1 >/dev/null 2>&1 && test_failed "File extraction."

    # Test whether -x defaults to the basename of the filename to extract if -o is not specified.
    pushd . >/dev/null 2>&1
    cd $testdir
    $fat_imgen -e -f img.img -x 2 # Extracts the file to the current directory.
    res=$?
    popd >/dev/null 2>&1
    test $res = 0 || test_failed "File extraction."
    sum=$(get_md5sum $testdir/2)
    test "$sum" = "8134478ce1a71aabbd80d77204c94cc0" || test_failed "File extraction (sum=[$sum])."

    #
    # Test whether 'extract all', after failing to extract a file because the
    # output file already exists (and overwrite mode isn't specified),
    # continues extracting other files that are present in the image.
    # This test should precede other tests that use the return value of the
    # 'extract all' mode because the correct return value when one or more
    # extract operations fail is tested here, and other tests depend on its
    # correctness.
    #

    pushd . >/dev/null 2>&1
    cd $testdir
    rm 0 # Remove the file '0', we will extract this file from the image.
    $fat_imgen -e -f img.img >/dev/null 2>&1 # Only extracts file '0', not file '2', because '2' already exists.
    res=$? # Return value should indicate failure, since file '2' already exists.
    popd >/dev/null 2>&1
    test $res = 0 && test_failed "File extraction."
    sum=$(get_md5sum $testdir/0)
    test "$sum" = "7215ee9c7d9dc229d2921a40e899ec5f" || test_failed "File extraction (sum=[$sum])."
    sum=$(get_md5sum $testdir/2)
    test "$sum" = "8134478ce1a71aabbd80d77204c94cc0" || test_failed "File extraction (sum=[$sum])."

    #
    # Test whether 'extract all' will overwrite existing files when the
    # overwrite mode *is* specified. It should.
    #

    pushd . >/dev/null 2>&1
    cd $testdir
    $fat_imgen -e -f $testdir/img.img -F
    res=$?
    popd >/dev/null 2>&1
    test $res = 0 || test_failed "File extraction."
    sum=$(get_md5sum $testdir/0)
    test "$sum" = "7215ee9c7d9dc229d2921a40e899ec5f" || test_failed "File extraction (sum=[$sum])."
    sum=$(get_md5sum $testdir/2)
    test "$sum" = "8134478ce1a71aabbd80d77204c94cc0" || test_failed "File extraction (sum=[$sum])."

    #
    # Test whether 'extract all' will overwrite existing files when the
    # overwrite mode is *not* specified. It shouldn't.
    #

    pushd . >/dev/null 2>&1
    cd $testdir
    $fat_imgen -e -f $testdir/img.img >/dev/null 2>&1
    res=$?
    popd >/dev/null 2>&1
    test $res = 0 && test_failed "File extraction."
}

# Create a temporary directory for the tests.
mkdir -p $testdir || exit 1

test_cmdline_syntax
test_ctests
test_boot_sector_creation
test_empty_image_creation
test_image_modification
test_image_file_extraction

exit_success
