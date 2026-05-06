#pragma once
#include <commslib_tcp/tcp.hpp>
#include <commslib_modbus/modbus.hpp>

namespace adapter_tcp_modbus {

inline void wire(commslib_tcp::TcpClient& tcp,
                 commslib_modbus::MasterChannel& ch)
{
    tcp.on_received = [&ch](const uint8_t* data, size_t len) {
        ch.push_rx(data, len);
    };
    ch.set_tx_callback([&tcp](const uint8_t* data, size_t len) {
        tcp.send(data, len);
    });
}

inline void wire(commslib_tcp::TcpConnection& conn,
                 commslib_modbus::SlaveChannel& ch)
{
    conn.on_received = [&ch](const uint8_t* data, size_t len) {
        ch.push_rx(data, len);
    };
    ch.set_tx_callback([&conn](const uint8_t* data, size_t len) {
        conn.send(data, len);
    });
}

} // namespace adapter_tcp_modbus
