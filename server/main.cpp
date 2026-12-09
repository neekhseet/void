#include <arpa/inet.h>
#include <cstdlib>
#include <err.h>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char **argv) {
  if (argc != 2) {
    err(EXIT_FAILURE, "wrong parameters");
  }

  int sd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sd == -1) {
    err(EXIT_FAILURE, "create socket error");
  }

  struct sockaddr_in sa{};
  socklen_t sa_len = sizeof(sa);

  sa.sin_family = AF_INET;
  sa.sin_addr.s_addr = htonl(INADDR_ANY);

  int port = std::stoi(argv[1]);
  if (port < 1 || port > 65535) {
    err(EXIT_FAILURE, "wrong port");
  }

  sa.sin_port = htons(port);

  int sa_bind = bind(sd, (struct sockaddr *)&sa, sa_len);
  if (sa_bind == -1) {
    close(sd);
    err(EXIT_FAILURE, "error binding");
  }
  return 0;
}