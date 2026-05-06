#pragma once
#include <commslib_tcp/tcp.hpp>
#include <commslib_dlt645/dlt645.hpp>

namespace adapter_tcp_dlt645 {

inline void wire(commslib_tcp::TcpClient& tcp,
                 commslib_dlt645::MasterChannel& ch)
{
    tcp.on_received = [&ch](const uint8_t* data, size_t len) {
        ch.push_rx(data, len);
    };
    ch.set_tx_callback([&tcp](const uint8_t* data, size_t len) {
        tcp.send(data, len);
    });
}

} // namespace adapter_tcp_dlt645
