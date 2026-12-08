#include <cstdlib>
#include <cstring>
#include <err.h>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <thread>
#include <unistd.h>

void receive_message(int sd) {
  char recv_buff[1024]{};
  sockaddr_in sender{};
  socklen_t sender_len = sizeof(sender);
  while (1) {
    int recv_bytes{};
    if ((recv_bytes = recvfrom(sd, recv_buff, sizeof(recv_buff), 0,
                               (struct sockaddr *)&sender, &sender_len)) ==
        -1) {
      err(EXIT_FAILURE, "fail while receive");
    }
    std::string message;
    message.assign(recv_buff, recv_bytes);
    std::cout << "\r\033[2K"
              << "another pc: " << message << "\n>: " << std::flush;
  }
}

int main(int argc, char **argv) {
  if (argc != 3)
    err(EXIT_FAILURE, "wrong parametres");

  int sd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sd == -1)
    err(EXIT_FAILURE, "socket");

  // our ip
  struct sockaddr_in sa;
  memset(&sa, 0, sizeof(sa));

  socklen_t addr_len = sizeof(sa);
  sa.sin_family = AF_INET;
  sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

  int port = std::stoi(argv[1]);
  if (port < 1 || port > 65535)
    err(EXIT_FAILURE, "wrong port");
  sa.sin_port = htons(port);

  int b = bind(sd, (struct sockaddr *)&sa, addr_len);
  if (b == -1) {
    err(EXIT_FAILURE, "bind");
    close(sd);
  }

  // friend ip
  struct sockaddr_in fr_sa;
  memset(&fr_sa, 0, sizeof(fr_sa));

  socklen_t fr_addr_len = sizeof(fr_sa);
  fr_sa.sin_family = AF_INET;
  fr_sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

  int fr_port = std::stoi(argv[2]);
  if (fr_port < 1 || fr_port > 65535)
    err(EXIT_FAILURE, "wrong port");

  fr_sa.sin_port = htons(fr_port);

  std::thread receive_thread(receive_message, sd);
  std::string buff{};
  while (std::cout << ">: " && std::getline(std::cin, buff)) {
    if (sendto(sd, buff.data(), buff.size(), 0, (struct sockaddr *)&fr_sa,
               fr_addr_len) == -1) {
      err(EXIT_FAILURE, "fail while sendto");
    };
  }

  close(sd);
  return 0;
}