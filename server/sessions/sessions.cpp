#include "sessions.hpp"

bool operator==(const ClientSession &a, const ClientSession &b)
{
    return a.addr.sin_port == b.addr.sin_port &&
           a.addr.sin_addr.s_addr == b.addr.sin_addr.s_addr;
}

bool operator==(const ClientSession &a, const sockaddr_in &b)
{
    return a.addr.sin_port == b.sin_port &&
           a.addr.sin_addr.s_addr == b.sin_addr.s_addr;
}