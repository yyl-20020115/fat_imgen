include_directories(../ ../fat12)
add_executable(tests tests.c ../error.c ../error.h)
target_link_libraries(tests fat12)