cmake_minimum_required(VERSION 3.18)
project(turbo-infer LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(TURBO_INFER_WITH_CUDA "Build with CUDA support" OFF)

# Enable llama.cpp common library
set(LLAMA_BUILD_COMMON ON CACHE BOOL "" FORCE)

# Add third_party/llama.cpp
add_subdirectory(third_party/llama.cpp)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/llama.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/llama.cpp/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/llama.cpp/ggml/include
)

# Source files
file(GLOB_RECURSE TURBO_INFER_SOURCES src/*.cpp src/*.c)

# Executable
add_executable(turbo_infer ${TURBO_INFER_SOURCES})

# Link llama.cpp libraries
target_link_libraries(turbo_infer PRIVATE llama llama-common)

# Compiler flags for performance
if(CMAKE_COMPILER_IS_GNUCC OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(turbo_infer PRIVATE -O3 -march=native -DNDEBUG)
endif()
