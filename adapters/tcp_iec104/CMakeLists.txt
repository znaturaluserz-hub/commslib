cmake_minimum_required(VERSION 3.21)
project(adapter_tcp_iec104 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

# Header-only adapter — no compiled sources needed.
add_library(adapter_tcp_iec104 INTERFACE)
add_library(adapter_tcp_iec104::adapter_tcp_iec104 ALIAS adapter_tcp_iec104)

target_include_directories(adapter_tcp_iec104 INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(adapter_tcp_iec104 INTERFACE
    commslib_tcp::commslib_tcp
    commslib_iec104::commslib_iec104
)
