#include "receiver.hpp"
#include "../../protocol/packet.hpp"
#include "../handlers/handlers.hpp"
#include "../heartbeat/heartbeat.hpp"
#include "../sessions/sessions.hpp"
#include <err.h>
#include <poll.h>
#include <vector>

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