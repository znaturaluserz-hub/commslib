#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <system_error>
#include <vector>

namespace commslib_serial {

enum class Parity   { None, Odd, Even };
enum class StopBits { One, OnePointFive, Two };

struct SerialConfig {
    std::string port;           // e.g. "COM3" / "/dev/ttyS0"
    uint32_t    baud_rate{9600};
    uint8_t     data_bits{8};
    Parity      parity{Parity::None};
    StopBits    stop_bits{StopBits::One};
    uint32_t    read_timeout_ms{0}; // 0 = no timeout
};

// ─────────────────────────────────────────────────────────────────────────────
//  SerialPort
//  Same sans-I/O boundary as TCP/UDP:
//    on_received  ← bytes arrive from the serial port
//    send()       → bytes go out to the serial port
//  Used by Modbus RTU and DLT645 (RS-485 / RS-232).
// ─────────────────────────────────────────────────────────────────────────────
class SerialPort {
public:
    SerialPort();
    ~SerialPort();

    SerialPort(const SerialPort&)            = delete;
    SerialPort& operator=(const SerialPort&) = delete;

    // ── Callbacks ─────────────────────────────────────────────────────────────
    std::function<void(const uint8_t*, size_t)> on_received;
    std::function<void(std::error_code)>         on_error;

    // ── Control ───────────────────────────────────────────────────────────────
    void open(const SerialConfig& cfg);
    void close();
    bool is_open() const;

    // ── Data out ──────────────────────────────────────────────────────────────
    void send(const uint8_t* data, size_t len);
    void send(const std::vector<uint8_t>& data);

    // ── Event loop ────────────────────────────────────────────────────────────
    void run();
    void run_once();
    void poll();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace commslib_serial
