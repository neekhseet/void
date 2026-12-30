#include "receiver.hpp"
#include "../../protocol/packet.hpp"
#include "../handlers/handlers.hpp"
#include <arpa/inet.h>
#include <atomic>
#include <iostream>
#include <poll.h>
#include <vector>

void receive_message(std::atomic_bool &stop_flag, int sd)
{
    std::vector<uint8_t> buff(PACKET_SIZE_LIMIT + 1);
    sockaddr_in sender{};
    socklen_t sender_len = sizeof(sender);
    int handleCode{0};

    pollfd pfd{};
    pfd.fd = sd;
    pfd.events = POLLIN;

    while (1)
    {
        int ret = poll(&pfd, 1, 10000);
        if (ret == -1)
            err(EXIT_FAILURE, "error while polling from client");
        if (ret == 0)
        {
            std::cout << "\nTimed out connection" << std::endl;
            stop_flag.store(true);
            handleCode = -1;
        }
        if (ret > 0 && (pfd.revents & POLLIN))
        {

            handleCode = 0;
            ssize_t recv_bytes{};

            if ((recv_bytes =
                     recvfrom(sd, buff.data(), buff.size(), 0,
                              (struct sockaddr *)&sender, &sender_len)) == -1)
            {
                err(EXIT_FAILURE, "fail while receive");
            }
            std::vector<uint8_t> payload(buff.begin(),
                                         buff.begin() + recv_bytes);

            auto restored = deserialize(payload);
            if (restored)
            {
                handleCode = handlePacket(sd, *restored, sender);
            }
        }

        if (handleCode == -1)
            return;
    }
}