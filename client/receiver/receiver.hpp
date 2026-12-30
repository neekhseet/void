#pragma once

#include <atomic>
void receive_message(std::atomic<bool> &stop_flag, int sd);