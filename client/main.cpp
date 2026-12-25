#include "../protocol/packet.hpp"
#include <arpa/inet.h>
#include <cstdlib>
#include <cstring>
#include <err.h>
#include <iostream>
#include <netinet/in.h>
#include <optional>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <thread>
#include <unistd.h>

void connect_server(int sd, const sockaddr_in server)
{
    sockaddr_in sender{};
    socklen_t sender_len = sizeof(sender);
    Packet p;
    p.status = Type::CONNECT;
    auto connect_packet = serialize(p);
    if (sendto(sd, connect_packet.data(), connect_packet.size(), 0,
               (const struct sockaddr *)&server, sizeof(server)) == -1)
    {
        err(EXIT_FAILURE, "fail while connecting, cant send request");
    };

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

void receive_message(int sd)
{
    std::vector<uint8_t> buff(PACKET_SIZE_LIMIT + 1);
    sockaddr_in sender{};
    socklen_t sender_len = sizeof(sender);
    while (1)
    {

        ssize_t recv_bytes{};
        if ((recv_bytes = recvfrom(sd, buff.data(), buff.size(), 0,
                                   (struct sockaddr *)&sender, &sender_len)) ==
            -1)
        {
            err(EXIT_FAILURE, "fail while receive");
        }
        std::vector<uint8_t> payload(buff.begin(), buff.begin() + recv_bytes);

        auto restored = deserialize(payload);
        if (!restored)
        {
            continue;
        }
        switch (restored->status)
        {
        case Type::CONNECT:
        {
            std::cout << "message of some type is here" << std::endl;
            break;
        }
        case Type::CONNECTED:
        {
            std::cout << "message of some type is here" << std::endl;
            break;
        }
        case Type::MESSAGE:
        {
            std::string message(restored->bytes.begin(), restored->bytes.end());
            std::cout << "\r\033[2K"
                      << "another pc: " << message << "\n>: " << std::flush;
        }
        case Type::DISCONNECT:
        {
            std::cout << "message of some type is here" << std::endl;
            break;
        }
        case Type::DISCONNECTED:
        {
            std::cout << "Disconnection succesfull! GL!" << std::endl;
            return;
            break;
        }
        case Type::PING:
        {
            std::string id(restored->bytes.begin(), restored->bytes.end());
            Packet p = createPacket(Type::PONG, id);
            auto stored = serialize(p);
            if (sendto(sd, stored.data(), stored.size(), 0,
                       (struct sockaddr *)&sender, sender_len) == -1)
            {
                err(EXIT_FAILURE, "fail while sendto");
            };
            break;
        }
        case Type::PONG:
        {
            std::cout << "message of some type is here" << std::endl;
            break;
        }
        case Type::SENDED:
        {
            std::cout << "sended back" << std::endl;
            break;
        }
        }
    }
}

int main(int argc, char **argv)
{
    if (argc != 4)
        err(EXIT_FAILURE, "wrong parametres");

    int sd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sd == -1)
        err(EXIT_FAILURE, "create socket error");

    struct sockaddr_in sa;
    memset(&sa, 0, sizeof(sa));

    socklen_t sa_len = sizeof(sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_ANY);

    int port = std::stoi(argv[1]);
    if (port < 1 || port > 65535)
        err(EXIT_FAILURE, "wrong port");
    sa.sin_port = htons(port);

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

    int dest_port = std::stoi(argv[3]);
    if (dest_port < 1 || dest_port > 65535)
        err(EXIT_FAILURE, "wrong port");

    dest_sa.sin_port = htons(dest_port);
    int ip_convert = inet_pton(AF_INET, argv[2], &dest_sa.sin_addr);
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
                auto stored = serialize(p);
                if (sendto(sd, stored.data(), stored.size(), 0,
                           (struct sockaddr *)&dest_sa, fr_addr_len) == -1)
                {
                    err(EXIT_FAILURE, "fail while sendto");
                };
                std::cout << "Send disconnect request..." << std::endl;
                break;
            }
        };
        Packet message = createPacket(Type::MESSAGE, buff);
        auto stored = serialize(message);
        if (sendto(sd, stored.data(), stored.size(), 0,
                   (struct sockaddr *)&dest_sa, fr_addr_len) == -1)
        {
            err(EXIT_FAILURE, "fail while sendto");
        };
    }

    receive_thread.join();
    close(sd);
    return 0;
}
