#pragma once
#include "../../protocol/packet.hpp"
#include "../sessions/sessions.hpp"

void handleConnect(int sd, const sockaddr_in src,
                   std::vector<ClientSession> &clients);
void handleMessage(int sd, const sockaddr_in src,
                   const std::vector<ClientSession> &clients, Packet p);
void handleDisconnect(int sd, const sockaddr_in src,
                      std::vector<ClientSession> &clients);
void handlePong(std::vector<ClientSession> &clients, const sockaddr_in src,
                Packet p);

void handlePacket(int sd, const Packet &p, const sockaddr_in &src,
                  std::vector<ClientSession> &clients);