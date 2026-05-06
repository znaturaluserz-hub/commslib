cmake_minimum_required(VERSION 3.21)

add_executable(tcp_echo_server echo_server.cpp)
target_link_libraries(tcp_echo_server PRIVATE commslib_tcp::commslib_tcp)

add_executable(tcp_echo_client echo_client.cpp)
target_link_libraries(tcp_echo_client PRIVATE commslib_tcp::commslib_tcp)
