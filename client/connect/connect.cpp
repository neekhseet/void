#include "connect.hpp"
#include "../../protocol/packet.hpp"
#include <iostream>

void connect_server(int sd, const sockaddr_in server)
{
    sockaddr_in sender{};
    socklen_t sender_len = sizeof(sender);
    Packet p;
    p.status = Type::CONNECT;
    if (send(sd, p, server) == -1)
    {
        warn("fail while send message");
    }

    std::vector<uint8_t> buffer(PACKET_SIZE_LIMIT + 1);

    while (1)
    {
        sender_len = sizeof(sender);
        ssize_t recv_bytes{};
        if ((recv_bytes = recvfrom(sd, buffer.data(), buffer.size(), 0,
                                   (struct sockaddr *)&sender,
                                   (socklen_t *)&sender_len)) == -1)
        {
            err(EXIT_FAILURE, "fail while get response on connect request");
        }

        if (recv_bytes >= 1)
        {
            if (sender.sin_addr.s_addr != server.sin_addr.s_addr ||
                sender.sin_port != server.sin_port)
            {
                continue;
            }
            std::vector<uint8_t> payload(buffer.begin(),
                                         buffer.begin() + recv_bytes);

            auto restored = deserialize(payload);
            if (!restored)
            {
                continue;
            }

            if (restored->status == Type::CONNECTED)
            {
                std::cout << "Connection successfull!" << std::endl;
                return;
            }
            else
                std::cout << "Connection not successfull, will try again."
                          << std::endl;
        }
    }
    return;
};
