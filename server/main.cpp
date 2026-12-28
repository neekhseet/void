#include "../protocol/packet.hpp"
#include "heartbeat/heartbeat.hpp"
#include "translator/translator.hpp"
#include <algorithm>
#include <arpa/inet.h>
#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <err.h>
#include <iostream>
#include <netinet/in.h>
#include <optional>
#include <poll.h>
#include <string>
#include <sys/poll.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <vector>

void handleConnect(int sd, const sockaddr_in src,
                   std::vector<ClientSession> &clients)
{
    auto translatedAddress = translateAddress(src);
    if (translatedAddress == std::nullopt)
    {
        warn("error translating address");
    }
    std::cout << "[CONNECT] " << translatedAddress->addr << ":"
              << translatedAddress->port << std::endl;
    Packet p = createPacket(Type::CONNECTED, "Succesfull connected!");
    if (send(sd, p, src) == -1)
    {
        warn("error while sending connected status back");
    }
    bool exists =
        std::find(clients.begin(), clients.end(), src) != clients.end();
    if (exists)
    {
        return;
    }
    ClientSession client;
    client.addr = src;
    clients.push_back(client);
    std::cout << "[CONNECT] " << translatedAddress->addr << ":"
              << translatedAddress->port << " successfull connected!"
              << std::endl;
    ping(sd, clients.back());
}

void handleMessage(int sd, const sockaddr_in src,
                   const std::vector<ClientSession> &clients, Packet p)
{

    bool exists =
        std::find(clients.begin(), clients.end(), src) != clients.end();
    if (!exists)
        return;
    for (const auto &client : clients)
    {
        if (!(client == src))
        {
            if (send(sd, p, client.addr) == -1)
            {
                warn("message not sended");
                break;
            }
        }
    }
    Packet sended = createPacket(Type::SENDED, "");
    if (send(sd, sended, src) == -1)
    {
        warn("message back not sended");
        return;
    }
    else
    {
        warn("message back successfull sended");
    };
}

void handleDisconnect(int sd, const sockaddr_in src,
                      std::vector<ClientSession> &clients)
{
    std::cout << "DISCONNECT" << std::endl;
    Packet p = createPacket(Type::DISCONNECTED, "Disconnect connected!");
    if (send(sd, p, src) == -1)
    {
        warn("error while sending disconnected status back");
    };
    auto it = std::find(clients.begin(), clients.end(), src);
    if (it == clients.end())
    {
        return;
    }
    clients.erase(it);
}

void handlePong(std::vector<ClientSession> &clients, const sockaddr_in src,
                Packet p)
{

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
    auto translatedAddress = translateAddress(src);
    if (translatedAddress == std::nullopt)
    {
        warn("error translating address");
        return;
    }
    std::cout << "[PONG] From " << translatedAddress->addr << ":"
              << translatedAddress->port << " with id: " << id << std::endl;
}

void handlePacket(int sd, const Packet &p, const sockaddr_in &src,
                  std::vector<ClientSession> &clients)
{
    switch (p.status)
    {
    case Type::CONNECT:
    {
        handleConnect(sd, src, clients);
        break;
    }
    case Type::CONNECTED:
        break;
    case Type::MESSAGE:
    {
        handleMessage(sd, src, clients, p);
        break;
    }

    case Type::DISCONNECT:
    {
        handleDisconnect(sd, src, clients);
        break;
    }
    case Type::DISCONNECTED:
    {
        break;
    }

    case Type::PING:
    {
        std::cout << "PING" << std::endl;
        break;
    }
    case Type::PONG:
    {
        handlePong(clients, src, p);
        break;
    }
    case Type::SENDED:
    {
        break;
    }
    }
}

void receive(int sd)
{
    std::vector<uint8_t> buffer(PACKET_SIZE_LIMIT + 1);
    sockaddr_in src{};
    socklen_t src_len{};
    std::vector<ClientSession> clients{};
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

int create_socket(std::string addr)
{

    int sd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sd == -1)
    {
        warn("create socket error");
        return -1;
    }

    struct sockaddr_in sa{};
    socklen_t sa_len = sizeof(sa);

    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_ANY);

    int port = std::stoi(addr);
    if (port < 1 || port > 65535)
    {
        warn("wrong port");
        return -1;
    }

    sa.sin_port = htons(port);

    int sa_bind = bind(sd, (struct sockaddr *)&sa, sa_len);
    if (sa_bind == -1)
    {
        warn("error binding");
        return -1;
    }
    receive(sd);

    close(sd);

    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        err(EXIT_FAILURE, "wrong parameters");
    }
    int sock = create_socket(argv[1]);
    return 0;
}
