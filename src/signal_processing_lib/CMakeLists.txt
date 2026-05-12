cmake_minimum_required(VERSION 3.14)
project(signal_processing_lib)
set(CMAKE_CXX_STANDARD 17)

# Header-only interface library
add_library(signal_processing INTERFACE)
target_include_directories(signal_processing INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# pybind11 Python module
find_package(pybind11 REQUIRED)
pybind11_add_module(signal_processing_py
  bindings/python_bindings.cpp
)
target_include_directories(signal_processing_py PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

install(DIRECTORY include/ DESTINATION include)
