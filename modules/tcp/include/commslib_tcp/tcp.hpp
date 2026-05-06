#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <system_error>

namespace commslib_tcp {

// ─────────────────────────────────────────────────────────────────────────────
//  Endpoint
// ─────────────────────────────────────────────────────────────────────────────
struct Endpoint {
    std::string host;
    uint16_t    port{0};
};

// ─────────────────────────────────────────────────────────────────────────────
//  TcpClient
//  Sans-I/O boundary:
//    on_received  → caller gets raw bytes, feeds them to any protocol module
//    send()       → caller pushes bytes from any protocol module out to the wire
// ─────────────────────────────────────────────────────────────────────────────
class TcpClient {
public:
    TcpClient();
    ~TcpClient();

    TcpClient(const TcpClient&)            = delete;
    TcpClient& operator=(const TcpClient&) = delete;
    TcpClient(TcpClient&&)                 = delete;
    TcpClient& operator=(TcpClient&&)      = delete;

    // ── Event callbacks (set before connect) ─────────────────────────────────
    std::function<void()>                             on_connected;
    std::function<void(const uint8_t*, size_t)>       on_received;
    std::function<void(std::error_code)>              on_disconnected;

    // ── Control ───────────────────────────────────────────────────────────────
    void connect(const Endpoint& ep);
    void close();

    // ── Data out ──────────────────────────────────────────────────────────────
    // Thread-safe: may be called from any thread after connect().
    void send(const uint8_t* data, size_t len);
    void send(const std::vector<uint8_t>& data);

    // ── Event loop ────────────────────────────────────────────────────────────
    // run()      — blocks until close() is called
    // run_once() — processes one pending event, blocks until one is ready
    // poll()     — processes all ready events, returns immediately
    void run();
    void run_once();
    void poll();

    bool is_connected() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// ─────────────────────────────────────────────────────────────────────────────
//  TcpConnection
//  Represents one accepted client connection inside TcpServer.
// ─────────────────────────────────────────────────────────────────────────────
class TcpConnection {
public:
    ~TcpConnection();

    TcpConnection(const TcpConnection&)            = delete;
    TcpConnection& operator=(const TcpConnection&) = delete;

    std::function<void(const uint8_t*, size_t)> on_received;
    std::function<void(std::error_code)>         on_disconnected;

    void send(const uint8_t* data, size_t len);
    void send(const std::vector<uint8_t>& data);
    void close();

    bool is_open() const;
    Endpoint remote_endpoint() const;

private:
    friend class TcpServer;

    struct Impl;
    explicit TcpConnection(std::unique_ptr<Impl>);
    std::unique_ptr<Impl> impl_;
};

// ─────────────────────────────────────────────────────────────────────────────
//  TcpServer
// ─────────────────────────────────────────────────────────────────────────────
class TcpServer {
public:
    TcpServer();
    ~TcpServer();

    TcpServer(const TcpServer&)            = delete;
    TcpServer& operator=(const TcpServer&) = delete;

    // Called for every accepted connection. Ownership of TcpConnection is
    // transferred to the caller via unique_ptr.
    std::function<void(std::unique_ptr<TcpConnection>)> on_accepted;

    void listen(const Endpoint& ep);
    void close();

    void run();
    void run_once();
    void poll();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace commslib_tcp
