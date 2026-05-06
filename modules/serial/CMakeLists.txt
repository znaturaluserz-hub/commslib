cmake_minimum_required(VERSION 3.21)
project(commslib_serial VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG        asio-1-30-2
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(asio)

add_library(asio_header_only INTERFACE)
target_include_directories(asio_header_only INTERFACE
    $<BUILD_INTERFACE:${asio_SOURCE_DIR}/asio/include>
)
target_compile_definitions(asio_header_only INTERFACE
    ASIO_STANDALONE
    ASIO_NO_DEPRECATED
)
if(WIN32)
    target_compile_definitions(asio_header_only INTERFACE
        _WIN32_WINNT=0x0601
        WIN32_LEAN_AND_MEAN
        NOMINMAX
    )
    target_link_libraries(asio_header_only INTERFACE ws2_32 mswsock)
endif()

add_library(commslib_serial src/serial_port.cpp)
add_library(commslib_serial::commslib_serial ALIAS commslib_serial)

target_include_directories(commslib_serial
    PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:include>
    PRIVATE src
)
target_link_libraries(commslib_serial PUBLIC asio_header_only)

if(BUILD_TESTING OR COMMSLIB_BUILD_TESTS)
    add_subdirectory(tests)
endif()

include(${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/install_module.cmake
        OPTIONAL RESULT_VARIABLE _found)
if(_found)
    install_module(TARGET commslib_serial NAMESPACE commslib_serial)
endif()
