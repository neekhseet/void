#pragma once
#include <cstdint>
#include <cstdlib>
#include <err.h>
#include <netinet/in.h>
#include <optional>
#include <vector>

#define PACKET_SIZE_LIMIT 255

enum class Type : uint8_t
{
    CONNECT = 0,
    CONNECTED = 1,
    MESSAGE = 2,
    DISCONNECT = 3,
    DISCONNECTED = 4,
    PING = 5,
    PONG = 6,
    SENDED = 7
};

struct Packet
{
    enum Type status;
    std::vector<uint8_t> bytes;
};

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

std::vector<uint8_t> serialize(const Packet &p);
std::optional<Packet> deserialize(const std::vector<uint8_t> &data);
void handlePacket(int sd, const Packet &p, const sockaddr_in &src,
                  std::vector<sockaddr_in> &clients);
void handlePacket(int sd, const Packet &p, const sockaddr_in &src);
Packet createPacket(const Type t, std::string payload);
int send(int sd, Packet packet, sockaddr_in dest);
