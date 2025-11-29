cmake_minimum_required(VERSION 3.10)
project(FAT_IMGEN C)
add_definitions(-D_CRT_SECURE_NO_WARNINGS)

include_directories(src)
add_subdirectory(src/fat12)

add_executable(fat_imgen 
    src/arg.c
    src/arg.h
    src/error.c
    src/main.c
    src/strip_path_and_ext.c
    src/error.h
    src/strip_path_and_ext.h
    src/compiler_specific.h
)
target_link_libraries(fat_imgen PRIVATE fat12)

add_subdirectory(src/tests)
