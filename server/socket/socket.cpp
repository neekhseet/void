#include "socket.hpp"
#include "../receiver/receiver.hpp"
#include <arpa/inet.h>
#include <err.h>
#include <poll.h>
#include <unistd.h>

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