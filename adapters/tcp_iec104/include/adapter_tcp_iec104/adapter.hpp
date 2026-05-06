#pragma once
#include <commslib_tcp/tcp.hpp>
#include <commslib_iec104/iec104.hpp>

namespace adapter_tcp_iec104 {

// Wire a TcpClient to an IEC104 Channel.
// After calling this, just drive tcp.run() — the protocol and network
// are fully connected. The caller is responsible for lifetime management.
inline void wire(commslib_tcp::TcpClient& tcp,
                 commslib_iec104::Channel& ch)
{
    tcp.on_received = [&ch](const uint8_t* data, size_t len) {
        ch.push_rx(data, len);
    };
    ch.set_tx_callback([&tcp](const uint8_t* data, size_t len) {
        tcp.send(data, len);
    });
}

// Wire a TcpConnection (server-side) to an IEC104 Channel.
inline void wire(commslib_tcp::TcpConnection& conn,
                 commslib_iec104::Channel& ch)
{
    conn.on_received = [&ch](const uint8_t* data, size_t len) {
        ch.push_rx(data, len);
    };
    ch.set_tx_callback([&conn](const uint8_t* data, size_t len) {
        conn.send(data, len);
    });
}

} // namespace adapter_tcp_iec104
