# ------------------------------------------------------------------------------
# Supermarket n-Cashier Case C Project
# ------------------------------------------------------------------------------
# CMakeLists.txt
# CMake configuration for the "supermarket_n_cashier" C project
#
# Purpose:
#   - Create the supermarket-1cash executable from source files in src/
#
# Structure:
#   - src/    → Contains the codes separated with modules 2 modules (define as many modules as team members)
#   - logs/  →  Input and Output of script runs
#
# ------------------------------------------------------------------------------

# CMake top-level build configuration
cmake_minimum_required(VERSION 3.10)

project(saloha-simulation-basic C)
message(STATUS "(${PROJECT_NAME}) Configuring saloha-simulation-basic C project...")

# Set language standard
# Set the required C standard to C11: required to use static_assert and other modern features.
set(CMAKE_C_STANDARD 11) 
set(CMAKE_C_STANDARD_REQUIRED ON)
message(STATUS " - (${PROJECT_NAME}) C standard set to C11")

# Collect all .c files inside src/
file(GLOB SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

# Create Executable 
add_executable(saloha ${SOURCES})

# Rename the output executable
set_target_properties(saloha PROPERTIES OUTPUT_NAME "saloha-basic")
message(STATUS " - (${PROJECT_NAME}) created executable 'saloha-basic.exe'")

# Include headers (they’re all in src/)
target_include_directories(saloha PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Add useful compiler warnings (MSVC vs GCC/Clang)
if (MSVC)
    target_compile_options(saloha PRIVATE /W4 /permissive-)
else()
    target_compile_options(saloha PRIVATE -Wall -Wextra -pedantic -g)
endif()

