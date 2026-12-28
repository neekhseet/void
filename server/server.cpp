#include "socket/socket.hpp"
#include <err.h>

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        err(EXIT_FAILURE, "wrong parameters");
    }
    int sock = create_socket(argv[1]);
    return 0;
}
