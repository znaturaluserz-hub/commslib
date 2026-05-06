// Echo client: connects, sends a message, prints the echo, then exits.
#include <commslib_tcp/tcp.hpp>
#include <cstdio>
#include <cstring>

int main() {
    using namespace commslib_tcp;

    TcpClient client;

    client.on_connected = [&client] {
        printf("Connected!\n");
        const char* msg = "Hello, commslib_tcp!\n";
        client.send(reinterpret_cast<const uint8_t*>(msg), strlen(msg));
    };

    client.on_received = [](const uint8_t* data, size_t len) {
        printf("Echo: %.*s", static_cast<int>(len), data);
    };

    client.on_disconnected = [](std::error_code ec) {
        printf("Disconnected: %s\n", ec.message().c_str());
    };

    client.connect({"127.0.0.1", 9000});
    client.run();
}
