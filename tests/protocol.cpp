#include "../protocol/packet.hpp"
#include <iostream>

int main(void)
{
    std::string message = "Hello, world!";
    Packet p;
    p.status = Type::MESSAGE;
    p.bytes.assign(message.begin(), message.end());
    auto serialized = serialize(p);
    auto restored = deserialize(serialized);
    std::string mess(restored->bytes.begin(), restored->bytes.end());
    std::cout << mess << '\n';
    std::cout << static_cast<int>(restored->status) << '\n';
    return 0;
}