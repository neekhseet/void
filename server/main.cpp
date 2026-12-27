#include "../generators/id.hpp"
#include "../protocol/packet.hpp"
#include <algorithm>
#include <arpa/inet.h>
#include <chrono>
#include <cstdlib>
#include <err.h>
#include <iostream>
#include <netinet/in.h>
#include <poll.h>
#include <string>
#include <sys/poll.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <vector>

struct Client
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

struct TranslatedAddres
{
    char addr[INET_ADDRSTRLEN]{};
    uint16_t port{};
};

std::optional<TranslatedAddres> translateAddress(sockaddr_in addr)
{
    TranslatedAddres translated{};
    char adr[INET_ADDRSTRLEN]{};
    if ((inet_ntop(AF_INET, (const void *)&(addr.sin_addr), translated.addr,
                   sizeof(adr))) == NULL)
    {
        std::cout << "error while translate addr.";
        return std::nullopt;
    };
    translated.port = ntohs(addr.sin_port);

    return translated;
}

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

bool operator==(Client &a, Client &b)
{
    return a.addr.sin_port == b.addr.sin_port &&
           a.addr.sin_addr.s_addr == b.addr.sin_addr.s_addr;
}

bool operator==(const Client &a, const sockaddr_in &b)
{
    return a.addr.sin_port == b.sin_port &&
           a.addr.sin_addr.s_addr == b.sin_addr.s_addr;
}

void ping(int sd, Client &client)
{
    std::string id = random_id(16);
    Packet p = createPacket(Type::PING, id);
    auto stored = serialize(p);
    if ((sendto(sd, stored.data(), stored.size(), 0,
                (const struct sockaddr *)&client.addr, sizeof(client.addr))) ==
        -1)
    {
        warn("message not sended...");
        return;
    };

    client.awaitingPong = true;
    client.lastPing = std::chrono::steady_clock::now();
    client.lastPingID = id;

    char adr[INET_ADDRSTRLEN]{};
    if ((inet_ntop(AF_INET, (const void *)&(client.addr.sin_addr), adr,
                   sizeof(adr))) == NULL)
    {
        std::cout << "error while translate addr.";
        return;
    };
    uint16_t port = ntohs(client.addr.sin_port);
    std::cout << "[PING] To " << adr << ":" << port << " with id: " << id
              << std::endl;
}

void heartbeat(int sd, std::vector<Client> &clients)
{
    auto now = std::chrono::steady_clock::now();

    for (auto client = clients.begin(); client != clients.end();)
    {
        if (!client->awaitingPong &&
            now - client->lastPing >= std::chrono::seconds(5))
        {
            ping(sd, *client);
        }
        else if (client->awaitingPong &&
                 (now - client->lastPing >= std::chrono::seconds(15)))
        {
            char adr[INET_ADDRSTRLEN]{};
            if ((inet_ntop(AF_INET, (const void *)&(client->addr.sin_addr), adr,
                           sizeof(adr))) == NULL)
            {
                std::cout << "error while translate addr.";
                return;
            };
            uint16_t port = ntohs(client->addr.sin_port);
            std::cout << "[DISCONNECTED] Have no PONG from " << adr << ":"
                      << port << std::endl;
            client = clients.erase(client);
            continue;
        }
        ++client;
    }
}

void handlePacket(int sd, const Packet &p, const sockaddr_in &src,
                  std::vector<Client> &clients)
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
        std::cout << "[CONNECT] " << adr << ":" << port << std::endl;
        Packet p = createPacket(Type::CONNECTED, "Succesfull connected!");
        std::vector<uint8_t> serialized = serialize(p);
        // if (sendto(sd, serialized.data(), serialized.size(), 0,
        //            (struct sockaddr *)&src, sizeof(src)) == -1)
        // {
        //     warn("error while sending connected status back");
        // }
        if (send(sd, serialized, src) == -1)
        {
            warn("error while sending connected status back");
        }
        bool exists =
            std::find(clients.begin(), clients.end(), src) != clients.end();
        if (exists)
        {
            return;
        }
        Client client;
        client.addr = src;
        clients.push_back(client);
        std::cout << "[CONNECT] " << adr << ":" << port
                  << " successfull connected!" << std::endl;
        ping(sd, clients.back());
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
                // if ((sendto(sd, stored.data(), stored.size(), 0,
                //             (const struct sockaddr *)&client.addr,
                //             sizeof(client.addr))) == -1)
                // {
                //     warn("message not sended...");
                //     break;
                // };
                if (send(sd, stored, client.addr) == -1)
                {
                    warn("message not sended...");
                    break;
                }
            }
        }
        Packet sended = createPacket(Type::SENDED, "");
        auto backStored = serialize(sended);
        if ((sendto(sd, backStored.data(), backStored.size(), 0,
                    (const struct sockaddr *)&src, sizeof(src))) == -1)
        {
            warn("message back not sended...");
            break;
        }
        else
        {
            warn("message back successfull sended");
        };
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
    {
        std::cout << "PING" << std::endl;
        break;
    }
    case Type::PONG:
    {
        char adr[INET_ADDRSTRLEN]{};
        if ((inet_ntop(AF_INET, (const void *)&(src.sin_addr), adr,
                       sizeof(adr))) == NULL)
        {
            std::cout << "error while translate addr.";
            return;
        };
        auto it = find(clients.begin(), clients.end(), src);

        if (it == clients.end())
            return;
        std::string id(p.bytes.begin(), p.bytes.end());
        if (it->lastPingID != id)
        {
            return;
        }
        it->awaitingPong = false;
        it->lastPong = std::chrono::steady_clock::now();
        uint16_t port = ntohs(src.sin_port);
        std::cout << "[PONG] From " << adr << ":" << port << " with id: " << id
                  << std::endl;
        break;
    }
    case Type::SENDED:
    {
        std::cout << "sended" << std::endl;
        break;
    }
    }
}

void receive(int sd)
{
    std::vector<uint8_t> buffer(PACKET_SIZE_LIMIT + 1);
    sockaddr_in src{};
    socklen_t src_len{};
    std::vector<Client> clients{};
    pollfd pfd{};
    pfd.fd = sd;
    pfd.events = POLLIN;
    while (1)
    {
        // todo: add error handling for poll
        int ret = poll(&pfd, 1, 1000);
        if (ret == -1)
            err(EXIT_FAILURE, "error while polling xdd");
        if (ret > 0 && (pfd.revents & POLLIN))
        {
            ssize_t recv_bytes{};
            src_len = sizeof(src);
            if ((recv_bytes = recvfrom(sd, buffer.data(), buffer.size(), 0,
                                       (struct sockaddr *)&src, &src_len)) ==
                -1)
            {
                err(EXIT_FAILURE, "fail while receive");
            }
            if (recv_bytes >= 1)
            {
                std::vector<unsigned char> payload(buffer.begin(),
                                                   buffer.begin() + recv_bytes);

                auto restored = deserialize(payload);

                if (restored)
                {
                    handlePacket(sd, *restored, src, clients);
                }
            }
        }

        heartbeat(sd, clients);
    }
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        err(EXIT_FAILURE, "wrong parameters");
    }

    int sd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sd == -1)
    {
        err(EXIT_FAILURE, "create socket error");
    }

    struct sockaddr_in sa{};
    socklen_t sa_len = sizeof(sa);

    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_ANY);

    int port = std::stoi(argv[1]);
    if (port < 1 || port > 65535)
    {
        err(EXIT_FAILURE, "wrong port");
    }

    sa.sin_port = htons(port);

    int sa_bind = bind(sd, (struct sockaddr *)&sa, sa_len);
    if (sa_bind == -1)
    {
        err(EXIT_FAILURE, "error binding");
    }
    receive(sd);
    close(sd);
    return 0;
}
