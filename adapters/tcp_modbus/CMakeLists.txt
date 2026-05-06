cmake_minimum_required(VERSION 3.21)
project(adapter_tcp_modbus LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

add_library(adapter_tcp_modbus INTERFACE)
add_library(adapter_tcp_modbus::adapter_tcp_modbus ALIAS adapter_tcp_modbus)

target_include_directories(adapter_tcp_modbus INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(adapter_tcp_modbus INTERFACE
    commslib_tcp::commslib_tcp
    commslib_modbus::commslib_modbus
)
