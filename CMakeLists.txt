cmake_minimum_required(VERSION 3.24)
project(.)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED on)
SET(CMAKE_OSX_DEPLOYMENT_TARGET 11.0)

add_compile_options(-Wall -g -O3 -fPIC)

set(BUILD_SHARED_LIBS OFF)

# Terminos library files
file(GLOB_RECURSE INCLUDE "./src/*.h")
file(GLOB_RECURSE SOURCES "./src/*.c")

# Make Terminos a shared library
add_library(Terminos SHARED ${SOURCES} ${INCLUDE} ${STB_SOURCES})
target_include_directories(Terminos PUBLIC "./src")

# Link all libraries together
target_link_libraries(Terminos PRIVATE "-framework CoreGraphics" "-framework CoreFoundation")
target_link_libraries(Terminos)
