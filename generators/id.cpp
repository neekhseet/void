#include "id.hpp"
#include <random>

std::string random_id(std::size_t length = 16)
{
    static constexpr char chars[] =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<std::size_t> pick(0, sizeof(chars) - 2);

    std::string id;
    id.reserve(length);
    while (length--)
        id += chars[pick(gen)];
    return id;
}