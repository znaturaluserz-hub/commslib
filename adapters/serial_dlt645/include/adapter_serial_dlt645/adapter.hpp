#pragma once
#include <commslib_serial/serial.hpp>
#include <commslib_dlt645/dlt645.hpp>

namespace adapter_serial_dlt645 {

inline void wire(commslib_serial::SerialPort& port,
                 commslib_dlt645::MasterChannel& ch)
{
    port.on_received = [&ch](const uint8_t* data, size_t len) {
        ch.push_rx(data, len);
    };
    ch.set_tx_callback([&port](const uint8_t* data, size_t len) {
        port.send(data, len);
    });
}

} // namespace adapter_serial_dlt645
