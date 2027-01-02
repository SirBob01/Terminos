cmake_minimum_required(VERSION 3.24)
project(.)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED on)
SET(CMAKE_OSX_DEPLOYMENT_TARGET 11.0)

add_compile_options(-Wall -g -O3 -fPIC)

add_subdirectory("../" "./Terminos")

# Compile each demo
file(GLOB EXAMPLES "./*.c")
foreach(example_path ${EXAMPLES})
    get_filename_component(example ${example_path} NAME_WE)
    add_executable(${example} ${example_path})
    target_link_libraries(${example} Terminos)
endforeach()