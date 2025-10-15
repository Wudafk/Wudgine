#pragma once

namespace Network {
    struct ServerConfig {
        unsigned short port = 7777;
        int maxClients = 32;
        std::string address = "0.0.0.0";
    };
}