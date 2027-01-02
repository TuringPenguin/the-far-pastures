cmake_minimum_required(VERSION 3.20)
project(TheFarPastures LANGUAGES C)

add_library(far_pastures_core STATIC
    src/camera/camera_movement.c
    src/camera/camera_timing.c
    src/math/vector2.c
    src/meadow_view.c
    src/player/player.c
    src/world/farming.c
    src/world/grid.c
    src/world/terrain.c
)
target_compile_features(far_pastures_core PUBLIC c_std_17)
target_include_directories(far_pastures_core PUBLIC src)
if(UNIX AND NOT APPLE)
    target_link_libraries(far_pastures_core PUBLIC m)
endif()

option(BUILD_GAME "Build the SDL3 game" ON)
if(BUILD_GAME)
    find_package(SDL3 CONFIG REQUIRED)
    add_executable(the_far_pastures src/main.c)
    target_link_libraries(the_far_pastures PRIVATE far_pastures_core SDL3::SDL3)
endif()

include(CTest)
if(BUILD_TESTING)
    foreach(test_name IN ITEMS camera_timing camera_movement meadow_view player_movement grid_picking terrain field_day farming)
        add_executable(test_${test_name} tests/${test_name}.c)
        target_link_libraries(test_${test_name} PRIVATE far_pastures_core)
        add_test(NAME ${test_name} COMMAND test_${test_name})
    endforeach()
endif()
