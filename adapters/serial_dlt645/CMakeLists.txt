cmake_minimum_required(VERSION 3.21)
project(adapter_serial_dlt645 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

add_library(adapter_serial_dlt645 INTERFACE)
add_library(adapter_serial_dlt645::adapter_serial_dlt645 ALIAS adapter_serial_dlt645)

target_include_directories(adapter_serial_dlt645 INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(adapter_serial_dlt645 INTERFACE
    commslib_serial::commslib_serial
    commslib_dlt645::commslib_dlt645
)
