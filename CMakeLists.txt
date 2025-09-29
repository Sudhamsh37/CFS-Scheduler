# Minimum CMake version required to build this project
cmake_minimum_required(VERSION 3.28.3)

# Prevent building in the source directory to avoid cluttering source files
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "Please create a separate build directory and run cmake from there")
endif()

# Define the project name and default language (C++)
project(cfs_scheduler)

# Set C++ standard to C++14
set(CMAKE_CXX_STANDARD 14)

# Ensure the specified C++ standard is strictly required
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compiler warning flags (show all warnings)
add_compile_options(-Wall -Wextra)

# Collect all source files for compilation
# "src/*.cpp" -> all cpp files in src folder
# "main.cpp" -> main program file
file(GLOB SOURCES 
    "src/*.cpp"
    "main.cpp"
)

# Create an executable target named "cfs_scheduler" using the collected source files
add_executable(cfs_scheduler ${SOURCES})

# Specify include directories for this target
# This tells the compiler where to find header files
target_include_directories(cfs_scheduler PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
