#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>
#include <string>
#include <array>

namespace commslib_goose {

// ─────────────────────────────────────────────────────────────────────────────
//  Types  (IEC 61850-8-1 GOOSE)
// ─────────────────────────────────────────────────────────────────────────────

// 6-byte MAC address
using MacAddress = std::array<uint8_t, 6>;

struct GooseConfig {
    MacAddress  src_mac{};
    MacAddress  dst_mac{0x01,0x0C,0xCD,0x01,0x00,0x00}; // IEC 61850 multicast
    uint16_t    app_id{0x0000};
    std::string gocb_ref;       // GOOSE Control Block reference
    std::string dataset_name;
    std::string go_id;
    uint32_t    conf_rev{1};
    // Retransmission schedule (IEC 61850 fast-retransmit pattern)
    // Times in ms: [T0, T1, T2, T3] — last value holds indefinitely
    std::vector<uint32_t> retransmit_schedule_ms{2, 2, 4, 8, 16, 32, 64, 128, 500, 1000};
};

// Generic data value (simplified — real impl uses ASN.1 BER)
struct DataValue {
    enum class Tag { Boolean, Int32, Float32, BitString, OctetString };
    Tag tag{Tag::Boolean};
    union {
        bool    b;
        int32_t i;
        float   f;
    } v{};
    std::vector<uint8_t> bytes; // for BitString / OctetString
};

struct GooseMessage {
    MacAddress            src_mac{};
    MacAddress            dst_mac{};
    uint16_t              app_id{0};
    std::string           gocb_ref;
    std::string           go_id;
    uint32_t              conf_rev{0};
    uint32_t              st_num{0};   // state number (increments on state change)
    uint32_t              sq_num{0};   // sequence number (increments on retransmit)
    bool                  test{false};
    bool                  needs_com{false};
    std::vector<DataValue> dataset;
};

// ─────────────────────────────────────────────────────────────────────────────
//  Publisher  (sans-I/O)
//  GOOSE is sent over raw Ethernet frames (EtherType 0x88B8).
//  The transport boundary is: on_tx gives you a complete Ethernet frame payload
//  to be sent via raw socket / pcap / any L2 transport.
// ─────────────────────────────────────────────────────────────────────────────
class Publisher {
public:
    explicit Publisher(GooseConfig cfg);
    ~Publisher();

    Publisher(const Publisher&)            = delete;
    Publisher& operator=(const Publisher&) = delete;

    // ── I/O boundary ──────────────────────────────────────────────────────────
    // Called when a frame needs to be sent (initial + retransmits).
    // data is a complete Ethernet frame (dst_mac + src_mac + ethertype + PDU).
    using TxCallback = std::function<void(const uint8_t* data, size_t len)>;
    void set_tx_callback(TxCallback cb);

    // Drive retransmit timer. Call every ~1 ms for accurate timing.
    void tick(uint32_t elapsed_ms);

    // ── Application API ───────────────────────────────────────────────────────
    // Publish a new state — increments stNum, resets retransmit schedule.
    void publish(const std::vector<DataValue>& dataset);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// ─────────────────────────────────────────────────────────────────────────────
//  Subscriber  (sans-I/O)
// ─────────────────────────────────────────────────────────────────────────────
class Subscriber {
public:
    Subscriber();
    ~Subscriber();

    Subscriber(const Subscriber&)            = delete;
    Subscriber& operator=(const Subscriber&) = delete;

    // ── I/O boundary ──────────────────────────────────────────────────────────
    // Feed raw Ethernet frame bytes received from L2 transport.
    void push_rx(const uint8_t* data, size_t len);

    // ── Application callbacks ─────────────────────────────────────────────────
    using MessageCallback = std::function<void(const GooseMessage&)>;
    void set_message_callback(MessageCallback cb);

    // Optionally filter by appId / gocbRef
    void subscribe(uint16_t app_id, const std::string& gocb_ref = {});

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace commslib_goose
