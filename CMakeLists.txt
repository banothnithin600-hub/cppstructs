cmake_minimum_required(VERSION 3.14)
project(cppstructs VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Header-only library: INTERFACE target, no .cpp to compile.
add_library(cppstructs INTERFACE)
target_include_directories(cppstructs INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(cppstructs INTERFACE cxx_std_17)

option(CPPSTRUCTS_BUILD_TESTS "Build cppstructs tests" ON)

if(CPPSTRUCTS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
