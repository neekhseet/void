#include "worker.hpp"
#include <functional>

template <typename Func, typename... Args>
void worker(std::atomic<bool> &stop_flag, Func &&callback, Args &&...args)
{
    if (!stop_flag.load())
    {
        std::invoke(callback, args...);
    }
    return;
}
