#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <optional>

namespace commslib_iec104 {

// ─────────────────────────────────────────────────────────────────────────────
//  Types
// ─────────────────────────────────────────────────────────────────────────────
enum class TypeId : uint8_t {
    M_SP_NA_1  = 1,   // Single-point information
    M_DP_NA_1  = 3,   // Double-point information
    M_ME_NA_1  = 9,   // Measured value, normalized
    M_ME_NB_1  = 11,  // Measured value, scaled
    M_ME_NC_1  = 13,  // Measured value, short float
    C_SC_NA_1  = 45,  // Single command
    C_DC_NA_1  = 46,  // Double command
    C_SE_NC_1  = 50,  // Set-point command, short float
    C_IC_NA_1  = 100, // Interrogation command
    C_CI_NA_1  = 101, // Counter interrogation command
};

enum class Cot : uint8_t {
    Periodic       = 1,
    Spontaneous    = 3,
    Initialized    = 4,
    Request        = 5,
    Activation     = 6,
    ActivationCon  = 7,
    DeactivationCon= 9,
    ActivationTerm = 10,
    InterrogatedByStation = 20,
};

struct QualityDescriptor {
    bool overflow{false};
    bool blocked{false};
    bool substituted{false};
    bool not_topical{false};
    bool invalid{false};
};

struct Asdu {
    TypeId              type_id;
    Cot                 cot;
    uint8_t             originator_address{0};
    uint16_t            common_address{1};
    uint32_t            ioa{0};         // Information Object Address
    std::vector<uint8_t> raw_value;     // type-specific payload
    QualityDescriptor   quality;
};

// ─────────────────────────────────────────────────────────────────────────────
//  Channel configuration (IEC 60870-5-104 parameters)
// ─────────────────────────────────────────────────────────────────────────────
struct ChannelConfig {
    uint32_t t1_ms{15000}; // Timeout for ACK of I-frames
    uint32_t t2_ms{10000}; // Timeout before sending S-frame
    uint32_t t3_ms{20000}; // Keepalive (TESTFR) interval
    uint8_t  k{12};        // Max unacknowledged I-frames sent
    uint8_t  w{8};         // Max unacknowledged I-frames received
};

// ─────────────────────────────────────────────────────────────────────────────
//  Channel
//  Pure protocol logic — zero I/O, zero threads.
//
//  Data boundary:
//    push_rx(data, len)  ← feed raw bytes from any transport
//    set_tx_callback()   → get raw bytes to send via any transport
//    tick(ms)            ← drive internal timers (call periodically)
// ─────────────────────────────────────────────────────────────────────────────
class Channel {
public:
    explicit Channel(ChannelConfig cfg = {});
    ~Channel();

    Channel(const Channel&)            = delete;
    Channel& operator=(const Channel&) = delete;

    // ── I/O boundary ──────────────────────────────────────────────────────────
    void push_rx(const uint8_t* data, size_t len);

    using TxCallback = std::function<void(const uint8_t* data, size_t len)>;
    void set_tx_callback(TxCallback cb);

    // Must be called regularly (e.g. every 100 ms) to drive T1/T2/T3 timers.
    void tick(uint32_t elapsed_ms);

    // ── Application callbacks ─────────────────────────────────────────────────
    using AsduCallback  = std::function<void(const Asdu&)>;
    using StateCallback = std::function<void(bool connected)>;

    void set_asdu_callback(AsduCallback cb);
    void set_state_callback(StateCallback cb);

    // ── Application API ───────────────────────────────────────────────────────
    void send_asdu(const Asdu& asdu);
    void send_interrogation_command(uint16_t common_address, uint8_t qoi = 20);

    // STARTDT / STOPDT (controlling station sends these)
    void send_startdt();
    void send_stopdt();

    bool is_active() const; // true after STARTDT_CON received

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace commslib_iec104
