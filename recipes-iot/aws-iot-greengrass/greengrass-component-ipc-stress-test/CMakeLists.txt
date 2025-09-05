cmake_minimum_required(VERSION 3.10)
project(ipc-stress-test)

set(CMAKE_C_STANDARD 99)

find_path(GGL_INCLUDE_DIR ggl/sdk.h)
find_library(GGL_LIBRARY NAMES libggl-sdk.a ggl-sdk PATHS /usr/lib)

if(NOT GGL_INCLUDE_DIR OR NOT GGL_LIBRARY)
    message(FATAL_ERROR "AWS Greengrass SDK Lite not found")
endif()

add_executable(ipc-stress-test main.c)

target_include_directories(ipc-stress-test PRIVATE ${GGL_INCLUDE_DIR})
target_link_libraries(ipc-stress-test ${GGL_LIBRARY} pthread)
