cmake_minimum_required(VERSION 3.15)
project(onboarding LANGUAGES C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 REQUIRED COMPONENTS graphics window system)

find_package(OpenGL REQUIRED)

add_executable(main
    main.cpp
    glext.h
    b2GLDraw.cpp
    b2GLDraw.h
)

target_link_libraries(main PRIVATE
    box2d
    sfml-graphics
    sfml-window
    sfml-system
    OpenGL::GL
)