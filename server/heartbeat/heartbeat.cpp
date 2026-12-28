#include "heartbeat.hpp"
#include "../../generators/id.hpp"
#include "../../protocol/packet.hpp"
#include "../translator/translator.hpp"
#include <iostream>
void ping(int sd, ClientSession &client)
{
    std::string id = random_id(16);
    Packet p = createPacket(Type::PING, id);
    auto stored = serialize(p);
    if (send(sd, p, client.addr) == -1)
    {
        warn("error while send ping");
        return;
    }

    client.awaitingPong = true;
    client.lastPing = std::chrono::steady_clock::now();
    client.lastPingID = id;

    auto translatedAddress = translateAddress(client.addr);
    std::cout << "[PING] To " << translatedAddress->addr << ":"
              << translatedAddress->port << " with id: " << id << std::endl;
}

void heartbeat(int sd, std::vector<ClientSession> &clients)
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
            auto translatedAddress = translateAddress(client->addr);
            if (translatedAddress == std::nullopt)
            {
                warn("error translating address");
            }
            std::cout << "[DISCONNECTED] Have no PONG from "
                      << translatedAddress->addr << ":"
                      << translatedAddress->port << std::endl;
            client = clients.erase(client);
            continue;
        }
        ++client;
    }
}