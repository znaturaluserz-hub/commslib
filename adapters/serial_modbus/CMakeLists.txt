cmake_minimum_required(VERSION 3.21)
project(adapter_serial_modbus LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

add_library(adapter_serial_modbus INTERFACE)
add_library(adapter_serial_modbus::adapter_serial_modbus ALIAS adapter_serial_modbus)

target_include_directories(adapter_serial_modbus INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(adapter_serial_modbus INTERFACE
    commslib_serial::commslib_serial
    commslib_modbus::commslib_modbus
)
