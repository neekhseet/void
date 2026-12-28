#include "translator.hpp"
#include <arpa/inet.h>
#include <iostream>

std::optional<TranslatedAddres> translateAddress(sockaddr_in addr)
{
    TranslatedAddres translated{};
    char adr[INET_ADDRSTRLEN]{};
    if ((inet_ntop(AF_INET, (const void *)&(addr.sin_addr), translated.addr,
                   sizeof(adr))) == NULL)
    {
        std::cout << "error while translate addr.";
        return std::nullopt;
    };
    translated.port = ntohs(addr.sin_port);

    return translated;
}