#include "receiver.hpp"

#include "../../protocol/packet.hpp"
#include "../handlers/handlers.hpp"
#include <arpa/inet.h>
#include <vector>

void receive_message(int sd)
{
    std::vector<uint8_t> buff(PACKET_SIZE_LIMIT + 1);
    sockaddr_in sender{};
    socklen_t sender_len = sizeof(sender);
    int handleCode{0};
    while (1)
    {
        handleCode = 0;
        ssize_t recv_bytes{};
        if ((recv_bytes = recvfrom(sd, buff.data(), buff.size(), 0,
                                   (struct sockaddr *)&sender, &sender_len)) ==
            -1)
        {
            err(EXIT_FAILURE, "fail while receive");
        }
        std::vector<uint8_t> payload(buff.begin(), buff.begin() + recv_bytes);

        auto restored = deserialize(payload);
        if (restored)
        {
            handleCode = handlePacket(sd, *restored, sender);
        }

        if (handleCode == -1)
            return;
    }
}