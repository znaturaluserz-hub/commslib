// Echo server: every accepted connection echoes received bytes back.
#include <commslib_tcp/tcp.hpp>
#include <cstdio>
#include <vector>

int main() {
    using namespace commslib_tcp;

    TcpServer server;
    std::vector<std::unique_ptr<TcpConnection>> conns;

    server.on_accepted = [&](std::unique_ptr<TcpConnection> conn) {
        printf("New connection from %s:%u\n",
               conn->remote_endpoint().host.c_str(),
               conn->remote_endpoint().port);

        auto* raw = conn.get();
        raw->on_received = [raw](const uint8_t* data, size_t len) {
            raw->send(data, len); // echo
        };
        raw->on_disconnected = [](std::error_code ec) {
            printf("Disconnected: %s\n", ec.message().c_str());
        };

        conns.push_back(std::move(conn));
    };

    server.listen({"0.0.0.0", 9000});
    printf("Echo server listening on :9000\n");
    server.run();
}
