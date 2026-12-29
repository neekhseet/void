#include "worker.hpp"
#include <functional>
#include <thread>

template <typename Func, typename... Args>
void worker(std::atomic<bool> &stop_flag, Func &&callback, Args &&...args)
{
    while (!stop_flag.load())
    {
        std::invoke(callback, args...);
    }
    return;
}
template <typename Func, typename... Args>
std::thread start_worker(std::atomic<bool> &stop_flag, Func &&callback,
                         Args &&...args)
{
    auto bound_args = std::make_tuple(std::forward<Args>(args)...);

    return std::thread(
        [&stop_flag, cb = std::forward<Func>(callback),
         tuple_args = std::move(bound_args)]() mutable
        {
            while (!stop_flag.load())
            {
                std::apply(cb, tuple_args);
                std::this_thread::sleep_for(std::chrono::milliseconds(300));
            }
        });
}