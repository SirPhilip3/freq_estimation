#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <simdjson.h>

#include <chrono>

// WebSocket++ Header-Only Includes
#include <websocketpp/config/asio_client.hpp>
#include <websocketpp/client.hpp>

#include "StreamService.hpp"

typedef websocketpp::client<websocketpp::config::asio_tls_client> tls_client;
typedef websocketpp::lib::shared_ptr<websocketpp::lib::asio::ssl::context> ssl_context_ptr;

using Clock = std::chrono::steady_clock;

// SSL Initialization for WSS
ssl_context_ptr on_tls_init(websocketpp::connection_hdl) {
    auto ctx = websocketpp::lib::make_shared<websocketpp::lib::asio::ssl::context>(
        websocketpp::lib::asio::ssl::context::tlsv12_client
    );
    return ctx;
}

// UTF-8 helpers used by decoder
static std::vector<std::pair<uint32_t,std::string>> utf8_codepoints_with_strings(const std::string &s) {
    std::vector<std::pair<uint32_t,std::string>> out;
    const unsigned char *data = reinterpret_cast<const unsigned char*>(s.data());
    size_t i = 0, n = s.size();
    while (i < n) {
        uint32_t cp = 0;
        size_t len = 1;
        unsigned char c = data[i];
        if ((c & 0x80) == 0) { cp = c; len = 1; }
        else if ((c & 0xE0) == 0xC0 && i + 1 < n) {
            cp = ((c & 0x1F) << 6) | (data[i+1] & 0x3F); len = 2;
        } else if ((c & 0xF0) == 0xE0 && i + 2 < n) {
            cp = ((c & 0x0F) << 12) | ((data[i+1] & 0x3F) << 6) | (data[i+2] & 0x3F); len = 3;
        } else if ((c & 0xF8) == 0xF0 && i + 3 < n) {
            cp = ((c & 0x07) << 18) | ((data[i+1] & 0x3F) << 12) | ((data[i+2] & 0x3F) << 6) | (data[i+3] & 0x3F); len = 4;
        } else {
            cp = c; len = 1;
        }
        out.emplace_back(cp, std::string(reinterpret_cast<const char*>(data + i), len));
        i += len;
    }

    // for (const auto &p : out) std::cout << p.first << ':' << p.second << '\n';
    return out;
}

static std::string first_utf8_char(const std::string &s) {
    if (s.empty()) return {};
    const unsigned char *data = reinterpret_cast<const unsigned char*>(s.data());
    unsigned char c = data[0];
    size_t len = 1;
    if ((c & 0x80) == 0) len = 1;
    else if ((c & 0xE0) == 0xC0) len = 2;
    else if ((c & 0xF0) == 0xE0) len = 3;
    else len = 4;
    if (len > s.size()) len = s.size();
    return s.substr(0, len);
}

// Blitzortung LZW-like decoder (mirrors https://github.com/akeamc/blitzortung)
static std::string blitzortung_decode(const std::string &ciphertext) {
    auto tokens = utf8_codepoints_with_strings(ciphertext);
    if (tokens.empty()) return {};
    std::string c = tokens[0].second;
    std::string prev = c;
    std::string out = c;
    std::vector<std::string> dict;
    for (size_t i = 1; i < tokens.size(); ++i) {
        uint32_t code = tokens[i].first;
        std::string a;
        if (code < 256) {
            a = tokens[i].second;
        } else {
            size_t idx = static_cast<size_t>(code - 256);
            if (idx < dict.size()) a = dict[idx];
            else a = prev + c;
        }
        out += a;
        std::string new_c = first_utf8_char(a);
        dict.push_back(prev + new_c);
        prev = a;
        c = new_c;
    }
    return out;
}

void StreamService::start() {
    if (running.exchange(true)) {
        std::cout << "Stream is already running.\n";
        return;
    }

    should_stop.store(false);
    client = std::make_unique<TlsClient>();
    worker = std::thread(&StreamService::run, this);
}

void StreamService::message_handler(websocketpp::connection_hdl, TlsClient::message_ptr msg) {

    const auto total_start = Clock::now();

    auto op = msg->get_opcode();
    const std::string& payload = msg->get_payload();

    if (op == websocketpp::frame::opcode::text) {
        
        const auto decode_start = Clock::now();
        std::string decoded = blitzortung_decode(payload);
        const auto decode_end = Clock::now();
        
        stats.add_decypher_delay(
            std::chrono::duration<double, std::nano>(decode_end - decode_start).count()
        );

        // Process the decoded message
        simdjson::dom::parser parser;
        simdjson::dom::element doc;
        
        auto error = parser.parse(decoded).get(doc);
        if (error) {
            std::cout << "[-] JSON parsing error: " << simdjson::error_message(error) << std::endl;
            return;
        }
        
        simdjson::dom::array signals;
        error = doc["sig"].get<simdjson::dom::array>().get(signals);

        if (error) {
            std::cout << "Missing or invalid 'sig' array: "
                    << simdjson::error_message(error) << '\n';
            return;
        }

        const auto insertion_start = Clock::now();

        for (simdjson::dom::element signal : signals) {
            int64_t station;

            error = signal["sta"].get_int64().get(station);
            if (error) {
                std::cout << "Invalid station ID: "
                        << simdjson::error_message(error) << '\n';
                continue;
            }
            sketchManager.insert(static_cast<std::uint64_t>(station));
        }

        const auto insertion_end = Clock::now();

        stats.add_insertion_delay(
            std::chrono::duration<double, std::nano>(insertion_end - insertion_start).count()
        );

    } else {
        std::cout << "not text opcode [binary frame] size="
                  << payload.size() << '\n';
    }

    stats.add_total_delay(
        std::chrono::duration<double, std::nano>(Clock::now() - total_start).count()
    );
}

// void StreamService::run() {
//     int retries = 0; //! stops after 5 succesfull connection 
//     while(retries < 5) {
//         printf("Attempting to connect to Blitzortung server (attempt %d)...\n", retries + 1);
//         for (const std::string& uri : servers) {
//             if (!running.load()) {
//                 break;
//             }

//             std::cerr << "Connection attempt " << ": " << uri << '\n';

//             if (!connect_and_run(uri)) {
//                 std::cerr << "Failed to connect to " << uri << " (attempts " << (retries + 1) << ")\n";
//                 ++retries;
//             }

//             if (should_stop.load()) {
//                 return;
//             }
//         }
//     }
//     running.store(false);
//     printf("Connection attempts exhausted.\n");
// }

void StreamService::run() {
    constexpr int maxErrors = 5;
    int errors = 0;
    int attempt = 0;

    while (errors < maxErrors && running.load() && !should_stop.load() && !servers.empty()) {
        for (const std::string& uri : servers) {
            // re-check every stop condition before each attempt
            if (errors >= maxErrors || !running.load() || should_stop.load()) {
                break;
            }

            std::cerr << "Connection attempt " << ++attempt << ": " << uri << '\n';

            if (!connect_and_run(uri)) {
                ++errors;
                std::cerr << "Failed to connect to " << uri
                          << " (errors " << errors << "/" << maxErrors << ")\n";
            }
        }
    }

    running.store(false);

    if (errors >= maxErrors) {
        printf("Connection attempts exhausted.\n");
    }
}

void StreamService::configure_client() {
    client->clear_access_channels(websocketpp::log::alevel::all);
    client->init_asio();
    client->set_tls_init_handler(&on_tls_init);

    // Send subscription handshake on connection open
    client->set_open_handler([this](websocketpp::connection_hdl hdl) {
        std::cout << "[+] Connected! Streaming incoming (decoded) text...\n" << std::endl;
        client->send(hdl, "{\"a\":111}", websocketpp::frame::opcode::text);
    });

    // Message handler: decode obfuscated text and print plain string
    client->set_message_handler([this](websocketpp::connection_hdl hdl, TlsClient::message_ptr msg) {
        this->message_handler(hdl, msg);
    });

    client->set_close_handler(
        [this](websocketpp::connection_hdl hdl) {
            websocketpp::lib::error_code ec;
            auto connection = client->get_con_from_hdl(hdl, ec);

            if (!ec) {
                std::cerr << "Connection closed. Remote code: "
                        << connection->get_remote_close_code()
                        << ", reason: "
                        << connection->get_remote_close_reason()
                        << '\n';
            }

            // running.store(false);
        }
    );

    client->set_fail_handler(
        [this](websocketpp::connection_hdl hdl) {
            websocketpp::lib::error_code ec;
            auto connection = client->get_con_from_hdl(hdl, ec);

            if (!ec) {
                std::cerr << "Connection failed: "
                        << connection->get_ec().message()
                        << '\n';
            }

            // running.store(false);
        }
    );
}

bool StreamService::connect_and_run(const std::string& uri) {
    client = std::make_unique<TlsClient>();
    configure_client();

    websocketpp::lib::error_code ec;
    auto con = client->get_connection(uri, ec);

    if (ec) {
        std::cerr << "Cannot connect to " << uri
                  << ": " << ec.message() << '\n';
        return false;
    }

    connection_handle = con->get_handle();

    con->append_header(
        "User-Agent",
        "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36"
    );
    con->append_header(
        "Origin",
        "https://map.blitzortung.org"
    );

    client->connect(con);
    client->run();

    return true;
}

void StreamService::stop() {
    if (!running.load() && !worker.joinable()) {
        return;
    }

    if (running.load()) {
        websocketpp::lib::error_code ec;

        client->close(
            connection_handle,
            websocketpp::close::status::going_away,
            "Stopping stream",
            ec
        );

        if (ec && ec != websocketpp::error::invalid_state) {
            std::cout << "Close error: "
                      << ec.message() << '\n';
        }

        should_stop.store(true);
    }
    if (worker.joinable()) {
        worker.join();
    }

    running.store(false);
    client.reset();
}

bool StreamService::status() {
    return running.load();
}

StreamService::~StreamService() {
    stop();
}