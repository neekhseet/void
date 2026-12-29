cmake_minimum_required(VERSION 4.4.3)

project(void)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(tests tests/protocol.cpp protocol/packet.cpp)
add_executable(client client/client.cpp protocol/packet.cpp client/connect/connect.cpp client/handlers/handlers.cpp client/receiver/receiver.cpp client/socket/socket.cpp client/typing/typing.cpp client/worker/worker.cpp)
add_executable(server server/server.cpp server/heartbeat/heartbeat.cpp server/translator/translator.cpp server/handlers/handlers.cpp server/sessions/sessions.cpp server/receiver/receiver.cpp server/socket/socket.cpp protocol/packet.cpp generators/id.cpp)

add_compile_options(-Wall -Wextra -Wpedantic -Wimplicit-fallthrough)