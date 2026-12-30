#pragma once

#include <atomic>
#include <netinet/in.h>

void typing(std::atomic<bool> &stop_flag, int sd, const sockaddr_in dest_sa);
