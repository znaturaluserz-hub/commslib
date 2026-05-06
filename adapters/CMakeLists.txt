cmake_minimum_required(VERSION 3.21)

if(COMMSLIB_BUILD_TCP AND COMMSLIB_BUILD_IEC104)
    add_subdirectory(tcp_iec104)
endif()

if(COMMSLIB_BUILD_TCP AND COMMSLIB_BUILD_MODBUS)
    add_subdirectory(tcp_modbus)
endif()

if(COMMSLIB_BUILD_TCP AND COMMSLIB_BUILD_DLT645)
    add_subdirectory(tcp_dlt645)
endif()

if(COMMSLIB_BUILD_SERIAL AND COMMSLIB_BUILD_MODBUS)
    add_subdirectory(serial_modbus)
endif()

if(COMMSLIB_BUILD_SERIAL AND COMMSLIB_BUILD_DLT645)
    add_subdirectory(serial_dlt645)
endif()
