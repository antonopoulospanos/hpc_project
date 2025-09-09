cmake_minimum_required(VERSION 3.10)

# Set project name
project(heat_diffusion)

# Specify the required C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define the include directories (headers)
#include_directories(${CMAKE_SOURCE_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Specify the source files
set(SOURCES
    main.cpp
    original_method.cpp
    array_structure_method.cpp
    flattened_vector_method.cpp
    var_opt_flat_vector.cpp
    add_hoist_flat_vector.cpp
    add_unroll_flat_vector.cpp
)

# Add the executable target
add_executable(heat_diffusion ${SOURCES})

# Add compiler warnings
if(MSVC)
    target_compile_options(heat_diffusion PRIVATE /W4)
else()
    target_compile_options(heat_diffusion PRIVATE -Wall -Wextra)
endif() 