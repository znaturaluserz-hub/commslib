#include "commslib_tcp/tcp.hpp"
#include "tcp_detail.hpp"

#include <asio.hpp>
#include <memory>

namespace commslib_tcp {

// ─────────────────────────────────────────────────────────────────────────────
//  TcpServer::Impl
// ─────────────────────────────────────────────────────────────────────────────
struct TcpServer::Impl {
    asio::io_context        ioc;
    asio::ip::tcp::acceptor acceptor{ioc};

    TcpServer* owner{nullptr};

    void do_accept() {
        // Construct the socket inside a shared_ptr so it survives into the lambda
        auto sock = std::make_shared<asio::ip::tcp::socket>(ioc);
        acceptor.async_accept(*sock, [this, sock](std::error_code ec) {
            if (!ec) {
                // Disable Nagle for low-latency industrial protocols
                sock->set_option(asio::ip::tcp::no_delay(true));
                sock->set_option(asio::socket_base::keep_alive(true));

                auto remote = sock->remote_endpoint();
                Endpoint ep{remote.address().to_string(), remote.port()};

                auto conn_impl = std::make_unique<TcpConnection::Impl>(std::move(*sock));
                conn_impl->remote = ep;

                auto conn = std::unique_ptr<TcpConnection>(
                    new TcpConnection(std::move(conn_impl)));

                // Start the read loop on the connection before handing it out
                conn->impl_->do_read();

                if (owner->on_accepted)
                    owner->on_accepted(std::move(conn));
            }
            // Keep accepting even after an error on one connection
            do_accept();
        });
    }
};

// ─────────────────────────────────────────────────────────────────────────────
//  TcpServer
// ─────────────────────────────────────────────────────────────────────────────
TcpServer::TcpServer() : impl_(std::make_unique<Impl>()) {
    impl_->owner = this;
}

TcpServer::~TcpServer() { close(); }

void TcpServer::listen(const Endpoint& ep) {
    asio::ip::tcp::endpoint endpoint(
        asio::ip::address::from_string(
            ep.host.empty() ? "0.0.0.0" : ep.host),
        ep.port);

    impl_->acceptor.open(endpoint.protocol());
    impl_->acceptor.set_option(asio::socket_base::reuse_address(true));
    impl_->acceptor.bind(endpoint);
    impl_->acceptor.listen(asio::socket_base::max_listen_connections);
    impl_->do_accept();
}

void TcpServer::close() {
    std::error_code ec;
    impl_->acceptor.close(ec);
}

void TcpServer::run()      { impl_->ioc.run(); }
void TcpServer::run_once() { impl_->ioc.run_one(); }
void TcpServer::poll()     { impl_->ioc.poll(); }

} // namespace commslib_tcp
