# ------------------------------------------------------------------------------
# Program for the analysis of the pseudo-random number generators (RNG)
# ------------------------------------------------------------------------------
# CMakeLists.txt
# CMake configuration for the "rng" C project
#
# Purpose:
#   - Create the rng executable from source files in src/
#
# Structure:
#   - src/    → Contains the code files (.c and .h)
#   - build/  → Directory for CMake build files (created during build with VS Code)
#   - log/    → Output of the program (created during execution)
#
# ------------------------------------------------------------------------------

# CMake top-level build configuration
cmake_minimum_required(VERSION 3.10)

project(rng C)
message(STATUS "(${PROJECT_NAME}) Configuring rng C project...")

# Set language standard
# Set the required C standard to C11: required to use static_assert and other modern features.
set(CMAKE_C_STANDARD 11) 
set(CMAKE_C_STANDARD_REQUIRED ON)
message(STATUS " - (${PROJECT_NAME}) C standard set to C11")

# Collect all .c files inside src/
file(GLOB SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

# Create Executable 
add_executable(rng ${SOURCES})

# Rename the output executable
set_target_properties(rng PROPERTIES OUTPUT_NAME "rng")
message(STATUS " - (${PROJECT_NAME}) created executable 'rng.exe'")

# Include headers (they’re all in src/)
target_include_directories(rng PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Add useful compiler warnings (MSVC vs GCC/Clang)
if (MSVC)
    target_compile_options(rng PRIVATE /W4 /permissive-)
else()
    target_compile_options(rng PRIVATE -Wall -Wextra -pedantic -g)
endif()

