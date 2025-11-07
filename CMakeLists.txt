cmake_minimum_required(VERSION 3.15)
project(sci_lib_demo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(pybind11 REQUIRED)

# Include directories
include_directories(include)
include_directories(src/cpp)

# Add C++ library
add_library(sci_lib_core STATIC
    src/cpp/math_functions.cpp
    src/cpp/data_processing.cpp
)

target_include_directories(sci_lib_core PUBLIC include)

# Set compile options for better performance
target_compile_options(sci_lib_core PRIVATE
    $<$<CXX_COMPILER_ID:GNU>:-O3 -march=native -fno-math-errno -fPIC>
    $<$<CXX_COMPILER_ID:Clang>:-O3 -march=native -fno-math-errno -fPIC>
    $<$<CXX_COMPILER_ID:MSVC>:/O2>
)

# Set position-independent code for shared library
set_property(TARGET sci_lib_core PROPERTY POSITION_INDEPENDENT_CODE ON)

# Python bindings
pybind11_add_module(sci_lib_demo_python
    src/cpp/bindings.cpp
)

target_link_libraries(sci_lib_demo_python PRIVATE sci_lib_core)

# Set properties for the Python module
set_target_properties(sci_lib_demo_python PROPERTIES
    OUTPUT_NAME sci_lib_demo
    SUFFIX ${PYTHON_MODULE_EXTENSION}
)

# Installation
install(TARGETS sci_lib_demo_python
    COMPONENT python
    LIBRARY DESTINATION .
)
