#pragma once
#include <atomic>

void worker(std::atomic<bool> &stop_flag, void (*callback)(int), int param);