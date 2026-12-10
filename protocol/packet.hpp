#pragma once
#include <cstdint>
#include <vector>

enum class Type : uint8_t { CONNECT, CONNECTED, MESSAGE, DISCONNECT, PING };

struct Packet {
  enum Type status;
  uint8_t len;
  std::vector<uint8_t> bytes;
};

std::vector<uint8_t> serialize(const Packet &p);
Packet deserealize(const std::vector<uint8_t> &data);