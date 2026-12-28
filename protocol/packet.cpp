#include "packet.hpp"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <optional>
#include <sys/socket.h>
#include <sys/types.h>

bool operator==(const ClientSession &a, const ClientSession &b)
{
    return a.addr.sin_port == b.addr.sin_port &&
           a.addr.sin_addr.s_addr == b.addr.sin_addr.s_addr;
}

bool operator==(const ClientSession &a, const sockaddr_in &b)
{
    return a.addr.sin_port == b.sin_port &&
           a.addr.sin_addr.s_addr == b.sin_addr.s_addr;
}

std::vector<uint8_t> serialize(const Packet &p)
{
    if (p.bytes.size() > PACKET_SIZE_LIMIT - 1)
    {
        errx(EXIT_FAILURE, "error while serialize, wrong size of packet");
    }

    std::vector<uint8_t> res;

    res.push_back(static_cast<uint8_t>(p.status));
    res.insert(res.end(), p.bytes.begin(), p.bytes.end());
    return res;
}

std::optional<Packet> deserialize(const std::vector<uint8_t> &data)
{
    if (data.empty() || data.size() > PACKET_SIZE_LIMIT)
    {
        return std::nullopt;
    }
    struct Packet p;

    switch (static_cast<Type>(data[0]))
    {
    case Type::CONNECT:
        p.status = Type::CONNECT;
        break;
    case Type::CONNECTED:
        p.status = Type::CONNECTED;
        break;
    case Type::MESSAGE:
        p.status = Type::MESSAGE;
        break;
    case Type::DISCONNECT:
        p.status = Type::DISCONNECT;
        break;
    case Type::DISCONNECTED:
        p.status = Type::DISCONNECTED;
        break;
    case Type::PING:
        p.status = Type::PING;
        break;
    case Type::PONG:
        p.status = Type::PONG;
        break;
    default:
        return std::nullopt;
    }

    p.bytes.assign(data.begin() + 1, data.end());

    return p;
}

Packet createPacket(const Type t, std::string payload)
{
    Packet p;
    p.status = t;
    std::vector<uint8_t> bytes(payload.begin(), payload.end());
    p.bytes = bytes;
    return p;
};

int send(int sd, Packet packet, sockaddr_in dest)
{
    auto serialized = serialize(packet);
    if ((sendto(sd, serialized.data(), serialized.size(), 0,
                (const struct sockaddr *)&dest, sizeof(dest))) == -1)
    {
        return -1;
    };
    return 1;
};
