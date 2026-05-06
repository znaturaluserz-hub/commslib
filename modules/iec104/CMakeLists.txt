cmake_minimum_required(VERSION 3.21)
project(commslib_iec104 VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── No external dependencies: pure protocol logic ─────────────────────────────
add_library(commslib_iec104
    src/channel.cpp
    src/codec.cpp
    src/state_machine.cpp
)
add_library(commslib_iec104::commslib_iec104 ALIAS commslib_iec104)

target_include_directories(commslib_iec104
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
    install_module(TARGET commslib_iec104 NAMESPACE commslib_iec104)
endif()
