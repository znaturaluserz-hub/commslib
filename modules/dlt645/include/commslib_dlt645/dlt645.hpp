#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>
#include <string>
#include <optional>

namespace commslib_dlt645 {

// ─────────────────────────────────────────────────────────────────────────────
//  Types  (DL/T 645-2007 multi-function energy meter)
// ─────────────────────────────────────────────────────────────────────────────
enum class ControlCode : uint8_t {
    ReadData       = 0x11, // Master → slave: read data
    ReadDataResp   = 0x91, // Slave  → master: read data response
    WriteData      = 0x14, // Master → slave: write data
    WriteDataResp  = 0x94, // Slave  → master: write data response
    BroadcastTime  = 0x08, // Master broadcast: set time
};

// DI3 DI2 DI1 DI0 — data identifier (4 bytes in the protocol)
struct DataIdentifier {
    uint8_t di[4]{0, 0, 0, 0};
};

struct Request {
    uint8_t        address[6]{0xFF,0xFF,0xFF,0xFF,0xFF,0xFF}; // meter address
    ControlCode    ctrl;
    DataIdentifier data_id;
    std::vector<uint8_t> data; // for write
};

struct Response {
    uint8_t        address[6]{};
    ControlCode    ctrl;
    DataIdentifier data_id;
    bool           is_error{false};
    uint8_t        error_code{0};
    std::vector<uint8_t> data;
};

// ─────────────────────────────────────────────────────────────────────────────
//  Codec  (stateless)
// ─────────────────────────────────────────────────────────────────────────────
class Codec {
public:
    std::vector<uint8_t> encode_request(const Request& req) const;

    // Returns true + populates resp + consumed on a complete frame.
    // Returns false if more bytes needed.
    // Throws on framing / checksum error.
    bool decode_response(const uint8_t* data, size_t len,
                         Response& resp, size_t& consumed) const;
};

// ─────────────────────────────────────────────────────────────────────────────
//  MasterChannel  (sans-I/O)
// ─────────────────────────────────────────────────────────────────────────────
struct MasterConfig {
    uint32_t response_timeout_ms{1000};
    uint8_t  max_retries{3};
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

} // namespace commslib_dlt645
