#pragma once
#include <cstdint>
#include <vector>

#define PACKET_SIZE_LIMIT 255

enum class Type : uint8_t {
  CONNECT = 1,
  CONNECTED = 2,
  MESSAGE = 3,
  DISCONNECT = 4,
  PING = 5
};

struct Packet {
  enum Type status;
  std::vector<uint8_t> bytes;
};

std::vector<uint8_t> serialize(const Packet &p);
Packet deserealize(const std::vector<uint8_t> &data);