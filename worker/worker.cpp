#include "worker.hpp"
#include <functional>

template <typename Func, typename... Args>
void worker(std::atomic<bool> &stop_flag, Func &&callback, Args &&...args)
{
    while (!stop_flag.load())
    {
        std::invoke(callback, args...);
    }
    return;
}
