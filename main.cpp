#include <cstring>
#include <cstdlib>
#include <err.h>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <iostream>

int main(void) 
{
  int sd = socket(AF_INET, SOCK_DGRAM, PF_INET);
  if (sd == -1) err(EXIT_FAILURE, "socket");

  struct sockaddr_in sa;
  memset(&sa, 0, sizeof(sa));
  socklen_t addr_len = sizeof(sa);
  sa.sin_family = AF_INET;
  sa.sin_addr.s_addr = htonl(INADDR_ANY);
  sa.sin_port = htons(8080);    
  int b = bind(sd, (struct sockaddr *)&sa, addr_len);
  if (b == -1) { err(EXIT_FAILURE, "bind"); close(sd); }
  std::string buff {};
  while (true)
  {
    std::cin >> buff;
    // if(sendto(sd, buff, buff.length(), MSG_DONTROUTE, )
  }
  close(sd);
  return 0;
}