#ifndef STREAMSERVICE_HPP
#define STREAMSERVICE_HPP

#include <iostream>
#include <thread>
#include <atomic>

#include <websocketpp/config/asio_client.hpp>
#include <websocketpp/client.hpp>

#include "SketchManager.hpp"
#include "Stats.hpp"

using TlsClient = websocketpp::client<websocketpp::config::asio_tls_client>;

class StreamService {    
private:

    std::vector<std::string> servers{
        "wss://ws1.blitzortung.org/",
        "wss://ws2.blitzortung.org/",
        "wss://ws7.blitzortung.org/",
        "wss://ws8.blitzortung.org/"
    };

    std::unique_ptr<TlsClient> client;
    websocketpp::connection_hdl connection_handle;

    SketchManager& sketchManager;
    std::thread worker;
    std::atomic<bool> running = false;
    std::atomic<bool> should_stop = false;

    Stats stats;

    void run();
    void message_handler(websocketpp::connection_hdl, TlsClient::message_ptr msg);
    bool connect_and_run(const std::string& uri);
    void configure_client();

public:
    StreamService(SketchManager& manager) : sketchManager(manager) {};
    ~StreamService();
    void start();
    void start(int seconds); //! not implemented
    void stop();
    bool status();
    const Stats& get_stats() const {
        return stats;
    }
};

#endif