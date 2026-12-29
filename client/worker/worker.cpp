#include "worker.hpp"

void worker(std::atomic<bool> &stop_flag, void (*callback)(int), int param)
{
    while (!stop_flag.load())
    {
        callback(param);
    }
    return;
}
