#include "commslib_tcp/tcp.hpp"
#include "tcp_detail.hpp"

#include <asio.hpp>
#include <vector>
#include <deque>
#include <mutex>
#include <atomic>

namespace commslib_tcp {

// ─────────────────────────────────────────────────────────────────────────────
//  TcpClient::Impl
// ─────────────────────────────────────────────────────────────────────────────
struct TcpClient::Impl {
    asio::io_context        ioc;
    asio::ip::tcp::socket   socket{ioc};
    asio::ip::tcp::resolver resolver{ioc};

    std::vector<uint8_t>    read_buf{detail::READ_BUFFER_SIZE};

    // Write queue – protected by write_mutex_.
    std::deque<detail::WriteItem> write_queue;
    std::mutex                    write_mutex;
    bool                          writing{false};

    std::atomic<bool> connected{false};

    TcpClient* owner{nullptr};

    // ── Async read loop ───────────────────────────────────────────────────────
    void do_read() {
        socket.async_read_some(
            asio::buffer(read_buf),
            [this](std::error_code ec, size_t n) {
                if (!ec) {
                    if (owner->on_received && n > 0)
                        owner->on_received(read_buf.data(), n);
                    do_read();
                } else {
                    connected = false;
                    if (owner->on_disconnected)
                        owner->on_disconnected(ec);
                }
            });
    }

    // ── Async write chain (one outstanding async_write at a time) ─────────────
    void do_write() {
        std::unique_lock<std::mutex> lk(write_mutex);
        if (writing || write_queue.empty()) return;
        writing = true;
        auto& item = write_queue.front();
        // Copy ref before releasing lock is unsafe; hold lock during async_write
        // initiation, then release – the buffer lives in the deque until popped.
        auto* data_ptr = item.data.data();
        auto  data_len = item.data.size();
        lk.unlock();

        asio::async_write(
            socket,
            asio::buffer(data_ptr, data_len),
            [this](std::error_code ec, size_t /*n*/) {
                {
                    std::lock_guard<std::mutex> g(write_mutex);
                    write_queue.pop_front();
                    writing = false;
                }
                if (ec) {
                    connected = false;
                    if (owner->on_disconnected)
                        owner->on_disconnected(ec);
                    return;
                }
                do_write();
            });
    }
};

// ─────────────────────────────────────────────────────────────────────────────
//  TcpClient
// ─────────────────────────────────────────────────────────────────────────────
TcpClient::TcpClient() : impl_(std::make_unique<Impl>()) {
    impl_->owner = this;
}

TcpClient::~TcpClient() { close(); }

void TcpClient::connect(const Endpoint& ep) {
    impl_->resolver.async_resolve(
        ep.host, std::to_string(ep.port),
        [this](std::error_code ec, asio::ip::tcp::resolver::results_type results) {
            if (ec) {
                if (on_disconnected) on_disconnected(ec);
                return;
            }
            asio::async_connect(
                impl_->socket, results,
                [this](std::error_code ec2, const asio::ip::tcp::endpoint&) {
                    if (ec2) {
                        if (on_disconnected) on_disconnected(ec2);
                        return;
                    }
                    // Enable TCP keep-alive
                    impl_->socket.set_option(asio::socket_base::keep_alive(true));
                    // Disable Nagle for low-latency industrial protocols
                    impl_->socket.set_option(asio::ip::tcp::no_delay(true));

                    impl_->connected = true;
                    if (on_connected) on_connected();
                    impl_->do_read();
                });
        });
}

void TcpClient::close() {
    std::error_code ec;
    impl_->socket.close(ec);
    impl_->connected = false;
    // Do not call on_disconnected here — close() is user-initiated.
}

void TcpClient::send(const uint8_t* data, size_t len) {
    if (!impl_->connected || len == 0) return;
    {
        std::lock_guard<std::mutex> lk(impl_->write_mutex);
        impl_->write_queue.push_back({{data, data + len}});
    }
    // Schedule do_write on the io_context thread to avoid races.
    asio::post(impl_->ioc, [this] { impl_->do_write(); });
}

void TcpClient::send(const std::vector<uint8_t>& data) {
    send(data.data(), data.size());
}

void TcpClient::run()      { impl_->ioc.run(); }
void TcpClient::run_once() { impl_->ioc.run_one(); }
void TcpClient::poll()     { impl_->ioc.poll(); }

bool TcpClient::is_connected() const { return impl_->connected.load(); }

// ─────────────────────────────────────────────────────────────────────────────
//  TcpConnection::Impl
// ─────────────────────────────────────────────────────────────────────────────
struct TcpConnection::Impl {
    asio::ip::tcp::socket socket;
    std::vector<uint8_t>  read_buf{detail::READ_BUFFER_SIZE};
    std::deque<detail::WriteItem> write_queue;
    std::mutex  write_mutex;
    bool        writing{false};
    bool        open{true};
    Endpoint    remote;

    TcpConnection* owner{nullptr};

    explicit Impl(asio::ip::tcp::socket s) : socket(std::move(s)) {}

    void do_read() {
        socket.async_read_some(
            asio::buffer(read_buf),
            [this](std::error_code ec, size_t n) {
                if (!ec) {
                    if (owner->on_received && n > 0)
                        owner->on_received(read_buf.data(), n);
                    do_read();
                } else {
                    open = false;
                    if (owner->on_disconnected)
                        owner->on_disconnected(ec);
                }
            });
    }

    void do_write() {
        std::unique_lock<std::mutex> lk(write_mutex);
        if (writing || write_queue.empty()) return;
        writing = true;
        auto* data_ptr = write_queue.front().data.data();
        auto  data_len = write_queue.front().data.size();
        lk.unlock();

        asio::async_write(
            socket,
            asio::buffer(data_ptr, data_len),
            [this](std::error_code ec, size_t) {
                {
                    std::lock_guard<std::mutex> g(write_mutex);
                    write_queue.pop_front();
                    writing = false;
                }
                if (ec) {
                    open = false;
                    if (owner->on_disconnected)
                        owner->on_disconnected(ec);
                    return;
                }
                do_write();
            });
    }
};

TcpConnection::TcpConnection(std::unique_ptr<Impl> impl)
    : impl_(std::move(impl))
{
    impl_->owner = this;
}

TcpConnection::~TcpConnection() { close(); }

void TcpConnection::send(const uint8_t* data, size_t len) {
    if (!impl_->open || len == 0) return;
    {
        std::lock_guard<std::mutex> lk(impl_->write_mutex);
        impl_->write_queue.push_back({{data, data + len}});
    }
    asio::post(impl_->socket.get_executor(), [this] { impl_->do_write(); });
}

void TcpConnection::send(const std::vector<uint8_t>& data) {
    send(data.data(), data.size());
}

void TcpConnection::close() {
    std::error_code ec;
    impl_->socket.close(ec);
    impl_->open = false;
}

bool TcpConnection::is_open() const { return impl_->open; }

Endpoint TcpConnection::remote_endpoint() const { return impl_->remote; }

} // namespace commslib_tcp
