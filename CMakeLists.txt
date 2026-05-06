cmake_minimum_required(VERSION 3.21)
project(commslib VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Build options ─────────────────────────────────────────────────────────────
option(COMMSLIB_BUILD_TCP     "Build TCP transport module"    ON)
option(COMMSLIB_BUILD_UDP     "Build UDP transport module"    ON)
option(COMMSLIB_BUILD_SERIAL  "Build Serial transport module" ON)
option(COMMSLIB_BUILD_IEC104  "Build IEC104 protocol module"  ON)
option(COMMSLIB_BUILD_MODBUS  "Build Modbus protocol module"  ON)
option(COMMSLIB_BUILD_DLT645  "Build DLT645 protocol module"  ON)
option(COMMSLIB_BUILD_GOOSE   "Build GOOSE protocol module"   ON)
option(COMMSLIB_BUILD_ADAPTERS "Build adapter glue modules"   ON)
option(COMMSLIB_BUILD_TESTS   "Build tests"                   ON)
option(COMMSLIB_BUILD_EXAMPLES "Build examples"               ON)

# ── Transport modules ─────────────────────────────────────────────────────────
if(COMMSLIB_BUILD_TCP)
    add_subdirectory(modules/tcp)
endif()

if(COMMSLIB_BUILD_UDP)
    add_subdirectory(modules/udp)
endif()

if(COMMSLIB_BUILD_SERIAL)
    add_subdirectory(modules/serial)
endif()

# ── Protocol modules ──────────────────────────────────────────────────────────
if(COMMSLIB_BUILD_IEC104)
    add_subdirectory(modules/iec104)
endif()

if(COMMSLIB_BUILD_MODBUS)
    add_subdirectory(modules/modbus)
endif()

if(COMMSLIB_BUILD_DLT645)
    add_subdirectory(modules/dlt645)
endif()

if(COMMSLIB_BUILD_GOOSE)
    add_subdirectory(modules/goose)
endif()

# ── Adapter glue layers ───────────────────────────────────────────────────────
if(COMMSLIB_BUILD_ADAPTERS)
    add_subdirectory(adapters)
endif()

# ── Testing ───────────────────────────────────────────────────────────────────
if(COMMSLIB_BUILD_TESTS)
    enable_testing()
endif()
