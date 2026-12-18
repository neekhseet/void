#include "packet.hpp"
#include <algorithm>
#include <arpa/inet.h>
#include <iostream>
#include <netinet/in.h>
#include <optional>
#include <sys/socket.h>
#include <sys/types.h>

bool operator==(const sockaddr_in &a, const sockaddr_in &b)
{
    return a.sin_port == b.sin_port && a.sin_addr.s_addr == b.sin_addr.s_addr;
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

void handlePacket(int sd, const Packet &p, const sockaddr_in &src,
                  std::vector<sockaddr_in> &clients)
{
    switch (p.status)
    {
    case Type::CONNECT:
    {

        char adr[INET_ADDRSTRLEN]{};
        if ((inet_ntop(AF_INET, (const void *)&(src.sin_addr), adr,
                       sizeof(adr))) == NULL)
        {
            std::cout << "error while translate addr.";
            return;
        };
        uint16_t port = ntohs(src.sin_port);
        std::cout << "[CONNECT]" << adr << port << std::endl;
        Packet p = createPacket(Type::CONNECTED, "Succesfull connected!");
        std::vector<uint8_t> serialized = serialize(p);
        if (sendto(sd, serialized.data(), serialized.size(), 0,
                   (struct sockaddr *)&src, sizeof(src)) == -1)
        {
            warn("error while sending connected status back");
        }
        bool exists =
            std::find(clients.begin(), clients.end(), src) != clients.end();
        if (exists)
        {
            return;
        }
        clients.push_back(src);
        break;
    }
    case Type::CONNECTED:
        std::cout << "CONNECTED" << std::endl;
        break;
    case Type::MESSAGE:
    {
        bool exists =
            std::find(clients.begin(), clients.end(), src) != clients.end();
        if (!exists)
            return;
        auto stored = serialize(p);
        for (const auto &client : clients)
        {
            if (!(client == src))
            {
                if ((sendto(sd, stored.data(), stored.size(), 0,
                            (const struct sockaddr *)&client,
                            sizeof(client))) == -1)
                {
                    warn("message not sended...");
                };
            }
        }
        break;
    }

    case Type::DISCONNECT:
    {
        std::cout << "DISCONNECT" << std::endl;
        Packet p = createPacket(Type::DISCONNECTED, "Disconnect connected!");
        std::vector<uint8_t> serialized = serialize(p);
        if (sendto(sd, serialized.data(), serialized.size(), 0,
                   (struct sockaddr *)&src, sizeof(src)) == -1)
        {
            warn("error while sending disconnected status back");
        }
        auto it = std::find(clients.begin(), clients.end(), src);
        if (it == clients.end())
        {
            return;
        }
        clients.erase(it);

        break;
    }
    case Type::DISCONNECTED:
    {
        std::cout << "DISCONNECTED" << std::endl;
        break;
    }

    case Type::PING:
        std::cout << "PING" << std::endl;

        break;
    }
}
