#pragma once
#include <arpa/inet.h>
#include <chrono>

struct ClientSession
{
    sockaddr_in addr;
    std::chrono::steady_clock::time_point lastPing =
        std::chrono::steady_clock::now();
    ;
    std::chrono::steady_clock::time_point lastPong =
        std::chrono::steady_clock::now();
    std::string lastPingID{};
    bool awaitingPong = false;
};

bool operator==(const ClientSession &a, const ClientSession &b);
bool operator==(const ClientSession &a, const sockaddr_in &b);
