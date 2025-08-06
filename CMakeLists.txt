cmake_minimum_required(VERSION 3.16)
project(cpu-star VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK4 REQUIRED gtk4)

# Include directories
include_directories(${GTK4_INCLUDE_DIRS})
include_directories(src)

# Link directories
link_directories(${GTK4_LIBRARY_DIRS})

# Add compiler flags
add_definitions(${GTK4_CFLAGS_OTHER})
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# Source files
set(SOURCES
    src/main.cpp
    src/cpu_monitor.cpp
    src/cpu_visualizer.cpp
    src/task_manager.cpp
)

# Create executable
add_executable(cpu-star ${SOURCES})

# Link libraries
target_link_libraries(cpu-star ${GTK4_LIBRARIES} pthread)

# Installation
install(TARGETS cpu-star DESTINATION bin)
