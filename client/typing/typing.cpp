#include "typing.hpp"
#include "../../protocol/packet.hpp"

#include <iostream>
#include <poll.h>
#include <unistd.h>

void typing(std::atomic<bool> &stop_flag, int sd, sockaddr_in dest_sa)
{
    std::string buff;
    pollfd input{STDIN_FILENO, POLLIN, 0};

    while (!stop_flag.load())
    {
        std::cout << ">: " << std::flush;

        int ready;
        do
        {
            ready = poll(&input, 1, 100);

            if (stop_flag.load())
                return;

            if (ready < 0)
            {
                warn("fail while polling stdin");
                return;
            }
        } while (ready == 0);

        if (!std::getline(std::cin, buff))
            return;

        if (buff.empty())
            continue;

        if (buff == "/exit")
        {
            Packet p = createPacket(Type::DISCONNECT, "");
            if (send(sd, p, dest_sa) == -1)
                warn("fail while trying disconnect");
            return;
        }

        if (buff[0] == '/')
            continue;

        Packet message = createPacket(Type::MESSAGE, buff);
        if (send(sd, message, dest_sa) == -1)
            warn("fail while send message");
    }
}