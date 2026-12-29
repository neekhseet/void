#include "socket.hpp"
#include "../../protocol/packet.hpp"
#include "../connect/connect.hpp"
#include "../receiver/receiver.hpp"
#include <arpa/inet.h>
#include <err.h>
#include <iostream>
#include <memory.h>
#include <thread>
#include <unistd.h>

int start(const char *port, const char *server_ip, const char *server_port)
{

    int sd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sd == -1)
        err(EXIT_FAILURE, "create socket error");

    struct sockaddr_in sa;
    memset(&sa, 0, sizeof(sa));

    socklen_t sa_len = sizeof(sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_ANY);

    int p = std::stoi(port);
    if (p < 1 || p > 65535)
        err(EXIT_FAILURE, "wrong port");
    sa.sin_port = htons(p);

    int b = bind(sd, (struct sockaddr *)&sa, sa_len);
    if (b == -1)
    {
        err(EXIT_FAILURE, "bind");
        close(sd);
    }

    struct sockaddr_in dest_sa;
    memset(&dest_sa, 0, sizeof(dest_sa));

    socklen_t fr_addr_len = sizeof(dest_sa);
    dest_sa.sin_family = AF_INET;

    int dest_port = std::stoi(server_port);
    if (dest_port < 1 || dest_port > 65535)
        err(EXIT_FAILURE, "wrong port");

    dest_sa.sin_port = htons(dest_port);
    int ip_convert = inet_pton(AF_INET, server_ip, &dest_sa.sin_addr);
    if (ip_convert == 0 || ip_convert == -1)
    {
        err(EXIT_FAILURE, "ip convert");
    }

    connect_server(sd, dest_sa);

    std::thread receive_thread(receive_message, sd);
    std::string buff{};
    while (std::cout << ">: " && std::getline(std::cin, buff))
    {
        if (buff.size() <= 0)
            continue;
        if (buff[0] == '/')
        {
            if (buff == "/exit")
            {
                Packet p = createPacket(Type::DISCONNECT, "");
                if (send(sd, p, dest_sa) == -1)
                {
                    warn("fail while send message");
                }
                std::cout << "Send disconnect request..." << std::endl;
                break;
            }
        };
        Packet message = createPacket(Type::MESSAGE, buff);

        if (send(sd, message, dest_sa) == -1)
        {
            warn("fail while send message");
        }
    }

    receive_thread.join();
    close(sd);

    return 0;
}