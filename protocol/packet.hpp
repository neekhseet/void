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

std::vector<uint8_t> serialize(const Packet &p);
std::optional<Packet> deserialize(const std::vector<uint8_t> &data);
void handlePacket(int sd, const Packet &p, const sockaddr_in &src,
                  std::vector<sockaddr_in> &clients);
void handlePacket(int sd, const Packet &p, const sockaddr_in &src);
Packet createPacket(const Type t, std::string payload);
int send(int sd, Packet packet, sockaddr_in dest);