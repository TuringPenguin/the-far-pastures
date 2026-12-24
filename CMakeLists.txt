cmake_minimum_required(VERSION 3.20)
project(TheFarPastures LANGUAGES C)

find_package(raylib CONFIG REQUIRED)

add_executable(the_far_pastures src/main.c)
target_compile_features(the_far_pastures PRIVATE c_std_17)
target_link_libraries(the_far_pastures PRIVATE raylib)
