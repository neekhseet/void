#include "packet.hpp"
#include <err.h>

std::vector<uint8_t> serialize(const Packet &p) {
  std::vector<uint8_t> res;
  res.push_back(static_cast<uint8_t>(p.status));
  if (p.bytes.size() > PACKET_SIZE_LIMIT) {
    errx(EXIT_FAILURE, "error while serialize, wrong size of packet");
  };
  res.push_back(static_cast<uint8_t>(p.bytes.size()));
  res.insert(res.end(), p.bytes.begin(), p.bytes.end());
  return res;
};
