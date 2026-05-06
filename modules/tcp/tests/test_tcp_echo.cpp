#include <gtest/gtest.h>
#include <commslib_tcp/tcp.hpp>
#include <thread>
#include <atomic>
#include <chrono>

using namespace commslib_tcp;
using namespace std::chrono_literals;

// Helper: run io on a background thread, join on scope exit.
struct IoThread {
    std::thread t;
    explicit IoThread(std::function<void()> fn) : t(std::move(fn)) {}
    ~IoThread() { if (t.joinable()) t.join(); }
};

TEST(TcpEcho, SendAndReceive) {
    constexpr uint16_t PORT = 19001;
    std::atomic<bool>  server_ready{false};
    std::atomic<size_t> bytes_echoed{0};

    // ── Server ────────────────────────────────────────────────────────────────
    TcpServer server;
    std::vector<std::unique_ptr<TcpConnection>> conns;

    server.on_accepted = [&](std::unique_ptr<TcpConnection> conn) {
        auto* raw = conn.get();
        raw->on_received = [raw](const uint8_t* d, size_t n) { raw->send(d, n); };
        conns.push_back(std::move(conn));
    };
    server.listen({"127.0.0.1", PORT});
    server_ready = true;

    IoThread server_thread([&server] { server.run(); });

    // ── Client ────────────────────────────────────────────────────────────────
    TcpClient client;
    std::string received_data;

    client.on_connected = [&client] {
        const char* msg = "ping";
        client.send(reinterpret_cast<const uint8_t*>(msg), 4);
    };
    client.on_received = [&](const uint8_t* d, size_t n) {
        received_data.append(reinterpret_cast<const char*>(d), n);
        bytes_echoed += n;
        client.close();
    };
    client.on_disconnected = [](std::error_code) {};

    // Wait for server to be ready
    while (!server_ready) std::this_thread::sleep_for(1ms);

    client.connect({"127.0.0.1", PORT});
    client.run();

    server.close();

    EXPECT_EQ(received_data, "ping");
}
