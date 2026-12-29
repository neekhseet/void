#include "socket/socket.hpp"
#include <arpa/inet.h>
#include <cstdlib>
#include <cstring>
#include <err.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    if (argc != 4)
        err(EXIT_FAILURE, "wrong parametres");

    start(argv[1], argv[2], argv[3]);
    return 0;
}
