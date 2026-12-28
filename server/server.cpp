#include "socket/socket.hpp"
#include <err.h>

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        err(EXIT_FAILURE, "wrong parameters");
    }
    int v = start(argv[1]);
    return 0;
}
