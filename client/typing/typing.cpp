#include "typing.hpp"
#include "../../protocol/packet.hpp"

#include <iostream>
void typing(int sd, const sockaddr_in dest_sa)
{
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
}