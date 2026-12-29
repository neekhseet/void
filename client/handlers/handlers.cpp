#include "handlers.hpp"

#include <iostream>

void handleMessage(Packet p)
{
    std::string message(p.bytes.begin(), p.bytes.end());
    std::cout << "\r\033[2K"
              << "another pc: " << message << "\n>: " << std::flush;
}

void handlePing(int sd, Packet p, const sockaddr_in src)
{
    std::string id(p.bytes.begin(), p.bytes.end());
    Packet pong = createPacket(Type::PONG, id);
    if (send(sd, pong, src) == -1)
    {
        warn("fail while send message");
    }
}

void handlePacket(int sd, const Packet &p, const sockaddr_in &src)
{
    switch (p.status)
    {
    case Type::CONNECT:
    {
        break;
    }
    case Type::CONNECTED:
    {
        break;
    }
    case Type::MESSAGE:
    {
        handleMessage(p);
        break;
    }
    case Type::DISCONNECT:
    {
        break;
    }
    case Type::DISCONNECTED:
    {
        break;
    }
    case Type::PING:
    {
        handlePing(sd, p, src);
        break;
    }
    case Type::PONG:
    {
        break;
    }
    case Type::SENDED:
    {
        break;
    }
    }
}