#pragma once
#include "../sessions/sessions.hpp"
#include <vector>

void ping(int sd, ClientSession &client);
void heartbeat(int sd, std::vector<ClientSession> &clients);