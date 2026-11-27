cmake_minimum_required(VERSION 4.3)

project(onboarding C)

set(CMAKE_C_STANDARD 17)

set(BOX2D_BUILD_TESTBED OFF CACHE BOOL "" FORCE)
set(BOX2D_BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)

add_subdirectory(box2d)

find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)

add_executable(main 
    b2draw_sdl.c
    main.c
)

target_link_libraries(main PRIVATE
    box2d
    PkgConfig::SDL2
    PkgConfig::SDL2_IMAGE
    m
)
