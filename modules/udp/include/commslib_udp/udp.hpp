#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <system_error>
#include <vector>

namespace commslib_udp {

struct Endpoint {
    std::string host;
    uint16_t    port{0};
};

// ─────────────────────────────────────────────────────────────────────────────
//  UdpSocket
//  Sans-I/O boundary identical to TCP: push_rx / tx_callback pattern.
//  Each datagram is delivered atomically to on_received.
// ─────────────────────────────────────────────────────────────────────────────
class UdpSocket {
public:
    UdpSocket();
    ~UdpSocket();

    UdpSocket(const UdpSocket&)            = delete;
    UdpSocket& operator=(const UdpSocket&) = delete;

    // ── Callbacks ─────────────────────────────────────────────────────────────
    std::function<void(const uint8_t*, size_t, const Endpoint& from)> on_received;
    std::function<void(std::error_code)>                               on_error;

    // ── Control ───────────────────────────────────────────────────────────────
    void bind(const Endpoint& local);
    // Join a multicast group (for GOOSE / IEC 61850 GOOSE reuse)
    void join_multicast(const std::string& group_addr);
    void close();

    // ── Data out ──────────────────────────────────────────────────────────────
    void send_to(const uint8_t* data, size_t len, const Endpoint& to);
    void send_to(const std::vector<uint8_t>& data, const Endpoint& to);

    // ── Event loop ────────────────────────────────────────────────────────────
    void run();
    void run_once();
    void poll();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace commslib_udp
