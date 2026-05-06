#pragma once
// Internal header shared between tcp_client.cpp and tcp_server.cpp.
// Not installed as a public header.

#ifdef _WIN32
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#endif

#include <asio.hpp>
#include <vector>
#include <deque>
#include <mutex>
#include <atomic>

namespace commslib_tcp::detail {

constexpr size_t READ_BUFFER_SIZE = 65536;

// Pending write item: owns the byte payload until it has been sent.
struct WriteItem {
    std::vector<uint8_t> data;
};

} // namespace commslib_tcp::detail
