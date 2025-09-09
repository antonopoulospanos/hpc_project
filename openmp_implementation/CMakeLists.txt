cmake_minimum_required(VERSION 3.10)

# Set project name
project(heat_diffusion)

# Specify the required C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Specify the Homebrew-installed LLVM compiler and flags (if necessary)
set(CMAKE_CXX_COMPILER "/opt/homebrew/opt/llvm/bin/clang++")

set(OpenMP_CXX_FLAGS "-fopenmp")
set(OpenMP_CXX_LIBRARIES "/opt/homebrew/opt/libomp/lib/libomp.dylib")
set(OpenMP_CXX_INCLUDE_DIRS "/opt/homebrew/opt/libomp/include")

# Add OpenMP flags for both compilers
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")

# Add OpenMP include directories
include_directories(${OpenMP_C_INCLUDE_DIRS} ${OpenMP_CXX_INCLUDE_DIRS})

# Define the include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Specify the source files
set(SOURCES
    main.cpp
    use_omp.cpp  # Rename or modify the file previously using MPI
)

# Add the executable target
add_executable(heat_diffusion ${SOURCES})

# Link OpenMP libraries explicitly
target_link_libraries(heat_diffusion ${OpenMP_CXX_LIBRARIES})

# Add compiler warnings
if(MSVC)
    target_compile_options(heat_diffusion PRIVATE /W4)
else()
    target_compile_options(heat_diffusion PRIVATE -Wall -Wextra)
endif()