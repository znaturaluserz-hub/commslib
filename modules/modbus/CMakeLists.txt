cmake_minimum_required(VERSION 3.21)
project(commslib_modbus VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(commslib_modbus
    src/codec.cpp
    src/master_channel.cpp
    src/slave_channel.cpp
)
add_library(commslib_modbus::commslib_modbus ALIAS commslib_modbus)

target_include_directories(commslib_modbus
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
    install_module(TARGET commslib_modbus NAMESPACE commslib_modbus)
endif()
