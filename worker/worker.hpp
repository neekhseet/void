#pragma once
#include <atomic>
#include <thread>

template <typename Func, typename... Args>
void worker(std::atomic<bool> &stop_flag, Func &&callback, Args &&...args);

template <typename Func, typename... Args>
std::thread start_worker(std::atomic<bool> &stop_flag, Func &&callback,
                         Args &&...args);