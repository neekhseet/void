#include "handlers.hpp"
#include "../../protocol/packet.hpp"
#include "../heartbeat/heartbeat.hpp"
#include "../sessions/sessions.hpp"
#include "../translator/translator.hpp"
#include <iostream>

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
    auto translatedAddress = translateAddress(src);
    std::cout << "[DISCONNECT] " << translatedAddress->addr << ":"
              << translatedAddress->port << std::endl;
    Packet p = createPacket(Type::DISCONNECTED, "");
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