cmake_minimum_required(VERSION 4.4.3)

project(void)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(void-tests tests/protocol.cpp protocol/packet.cpp)
add_executable(void-client client/main.cpp protocol/packet.cpp)
add_executable(void-server server/main.cpp server/heartbeat/heartbeat.cpp server/translator/translator.cpp protocol/packet.cpp generators/id.cpp)

add_compile_options(-Wall -Wextra -Wpedantic -Wimplicit-fallthrough)