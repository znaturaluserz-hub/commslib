cmake_minimum_required(VERSION 3.21)
project(commslib_tcp VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Standalone Asio (header-only, no Boost) ───────────────────────────────────
# When building as part of the monorepo the root CMakeLists already provides
# this via FetchContent. When building standalone we fetch it here.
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
    ASIO_STANDALONE          # no Boost
    ASIO_NO_DEPRECATED
)
if(WIN32)
    target_compile_definitions(asio_header_only INTERFACE
        _WIN32_WINNT=0x0601  # Windows 7+
        WIN32_LEAN_AND_MEAN
        NOMINMAX
    )
    target_link_libraries(asio_header_only INTERFACE ws2_32 mswsock)
endif()

# ── Library target ────────────────────────────────────────────────────────────
add_library(commslib_tcp
    src/tcp_client.cpp
    src/tcp_server.cpp
)

target_include_directories(commslib_tcp
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        src
)

target_link_libraries(commslib_tcp
    PUBLIC  asio_header_only
)

# ── Alias so callers can use commslib_tcp::commslib_tcp ───────────────────────
add_library(commslib_tcp::commslib_tcp ALIAS commslib_tcp)

# ── Tests ─────────────────────────────────────────────────────────────────────
if(BUILD_TESTING OR COMMSLIB_BUILD_TESTS)
    add_subdirectory(tests)
endif()

# ── Examples ──────────────────────────────────────────────────────────────────
if(COMMSLIB_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# ── Install ───────────────────────────────────────────────────────────────────
include(${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/install_module.cmake
        OPTIONAL RESULT_VARIABLE _install_module_found)
if(_install_module_found)
    install_module(TARGET commslib_tcp NAMESPACE commslib_tcp)
endif()
