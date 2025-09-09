cmake_minimum_required(VERSION 3.10)

# Set project name
project(heat_diffusion)

# Specify the required C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find and enable MPI
find_package(MPI REQUIRED)
include_directories(${MPI_INCLUDE_PATH})

# Define the include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Specify the source files
set(SOURCES
    main.cpp
    use_mpi.cpp
)

# Add the executable target
add_executable(heat_diffusion ${SOURCES})

# Link MPI
target_link_libraries(heat_diffusion MPI::MPI_CXX)

# Add compiler warnings
if(MSVC)
    target_compile_options(heat_diffusion PRIVATE /W4)
else()
    target_compile_options(heat_diffusion PRIVATE -Wall -Wextra)
endif()