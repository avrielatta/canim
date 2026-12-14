cmake_minimum_required(VERSION 4.1)
project(canim C)

find_package(raylib 3.0 REQUIRED)

set(CMAKE_C_STANDARD 99)

add_executable(${PROJECT_NAME} main.c
        shapes.h
        scene.h
        app.h
        app.c)

target_link_libraries(${PROJECT_NAME} raylib)

if (APPLE)
    target_link_libraries(${PROJECT_NAME} "-framework IOKit")
    target_link_libraries(${PROJECT_NAME} "-framework Cocoa")
    target_link_libraries(${PROJECT_NAME} "-framework OpenGL")
endif()