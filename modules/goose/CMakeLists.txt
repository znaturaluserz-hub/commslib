cmake_minimum_required(VERSION 3.21)
project(commslib_goose VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# GOOSE has no transport dependency — raw Ethernet frames are pure bytes.
add_library(commslib_goose
    src/publisher.cpp
    src/subscriber.cpp
    src/codec.cpp
)
add_library(commslib_goose::commslib_goose ALIAS commslib_goose)

target_include_directories(commslib_goose
    PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:include>
    PRIVATE src
)

if(BUILD_TESTING OR COMMSLIB_BUILD_TESTS)
    add_subdirectory(tests)
endif()

if(COMMSLIB_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

include(${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/install_module.cmake
        OPTIONAL RESULT_VARIABLE _found)
if(_found)
    install_module(TARGET commslib_goose NAMESPACE commslib_goose)
endif()
