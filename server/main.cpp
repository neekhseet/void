#include "../protocol/packet.hpp"
#include "handlers/handlers.hpp"
#include "heartbeat/heartbeat.hpp"
#include <arpa/inet.h>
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
