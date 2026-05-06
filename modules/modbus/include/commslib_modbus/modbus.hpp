#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>
#include <string>

namespace commslib_modbus {

// ─────────────────────────────────────────────────────────────────────────────
//  Types
// ─────────────────────────────────────────────────────────────────────────────
enum class FunctionCode : uint8_t {
    ReadCoils              = 0x01,
    ReadDiscreteInputs     = 0x02,
    ReadHoldingRegisters   = 0x03,
    ReadInputRegisters     = 0x04,
    WriteSingleCoil        = 0x05,
    WriteSingleRegister    = 0x06,
    WriteMultipleCoils     = 0x0F,
    WriteMultipleRegisters = 0x10,
};

enum class FrameMode { RTU, TCP };

struct Request {
    uint8_t      unit_id{1};
    FunctionCode function_code;
    uint16_t     start_address{0};
    uint16_t     quantity{1};
    std::vector<uint16_t> write_data; // for write functions
};

struct Response {
    uint8_t      unit_id{0};
    FunctionCode function_code;
    bool         is_exception{false};
    uint8_t      exception_code{0};
    std::vector<uint16_t> data;
};

// ─────────────────────────────────────────────────────────────────────────────
//  Codec  (stateless, no I/O — unit-testable in isolation)
// ─────────────────────────────────────────────────────────────────────────────
class Codec {
public:
    explicit Codec(FrameMode mode);

    std::vector<uint8_t> encode_request(const Request& req) const;

    // Returns false and leaves resp untouched if frame is incomplete.
    // Returns true and populates resp on success.
    // Throws std::runtime_error on framing error / bad CRC.
    bool decode_response(const uint8_t* data, size_t len,
                         Response& resp, size_t& consumed) const;

private:
    FrameMode mode_;
};

// ─────────────────────────────────────────────────────────────────────────────
//  MasterChannel
//  Sans-I/O: no threads, no sockets.
//
//  push_rx(data, len)  ← feed raw bytes from TCP / serial / any source
//  set_tx_callback()   → raw bytes to send out
//  tick(ms)            ← drive request timeout
// ─────────────────────────────────────────────────────────────────────────────
struct MasterConfig {
    FrameMode frame_mode{FrameMode::TCP};
    uint32_t  response_timeout_ms{1000};
    uint8_t   max_retries{3};
};

class MasterChannel {
public:
    explicit MasterChannel(MasterConfig cfg = {});
    ~MasterChannel();

    MasterChannel(const MasterChannel&)            = delete;
    MasterChannel& operator=(const MasterChannel&) = delete;

    // ── I/O boundary ──────────────────────────────────────────────────────────
    void push_rx(const uint8_t* data, size_t len);

    using TxCallback = std::function<void(const uint8_t* data, size_t len)>;
    void set_tx_callback(TxCallback cb);

    void tick(uint32_t elapsed_ms);

    // ── Application API ───────────────────────────────────────────────────────
    using ResponseCallback = std::function<void(std::error_code, const Response&)>;

    void send_request(const Request& req, ResponseCallback cb);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// ─────────────────────────────────────────────────────────────────────────────
//  SlaveChannel
// ─────────────────────────────────────────────────────────────────────────────
class SlaveChannel {
public:
    explicit SlaveChannel(uint8_t unit_id, FrameMode mode = FrameMode::TCP);
    ~SlaveChannel();

    SlaveChannel(const SlaveChannel&)            = delete;
    SlaveChannel& operator=(const SlaveChannel&) = delete;

    // ── I/O boundary ──────────────────────────────────────────────────────────
    void push_rx(const uint8_t* data, size_t len);

    using TxCallback = std::function<void(const uint8_t* data, size_t len)>;
    void set_tx_callback(TxCallback cb);

    // ── Application callbacks ─────────────────────────────────────────────────
    // Called when master reads coils; handler fills out_values.
    using ReadCoilsHandler     = std::function<void(uint16_t addr, uint16_t count,
                                                     std::vector<bool>& out_values)>;
    using ReadRegistersHandler = std::function<void(uint16_t addr, uint16_t count,
                                                     std::vector<uint16_t>& out_values)>;
    using WriteCoilsHandler    = std::function<void(uint16_t addr,
                                                     const std::vector<bool>& values)>;
    using WriteRegistersHandler= std::function<void(uint16_t addr,
                                                     const std::vector<uint16_t>& values)>;

    void set_read_coils_handler(ReadCoilsHandler h);
    void set_read_registers_handler(ReadRegistersHandler h);
    void set_write_coils_handler(WriteCoilsHandler h);
    void set_write_registers_handler(WriteRegistersHandler h);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace commslib_modbus
