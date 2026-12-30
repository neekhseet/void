#include "socket.hpp"
#include "../../worker/worker.hpp"
#include "../connect/connect.hpp"
#include "../receiver/receiver.hpp"
#include "../typing/typing.hpp"
#include <arpa/inet.h>
#include <atomic>
#include <err.h>
#include <functional>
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
    std::atomic<bool> stop_flag{false};

    auto receive_thread =
        start_worker(stop_flag, receive_message, std::ref(stop_flag), sd);
    typing(stop_flag, sd, dest_sa);

    stop_flag.store(true);
    receive_thread.join();
    close(sd);

    return 0;
}