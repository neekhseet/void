#pragma once
#include <netinet/in.h>
#include <optional>

struct TranslatedAddres
{
    char addr[INET_ADDRSTRLEN]{};
    uint16_t port{};
};

std::optional<TranslatedAddres> translateAddress(sockaddr_in addr);