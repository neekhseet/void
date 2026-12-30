#pragma once

#include "../../protocol/packet.hpp"

void handleMessage(Packet p);
void handlePing(int sd, Packet p, const sockaddr_in src);
int handlePacket(int sd, const Packet &p, const sockaddr_in &src);