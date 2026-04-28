cmake_minimum_required(VERSION 3.10)
project(FileTransfer)

set(CMAKE_CXX_STANDARD 17)

find_package(Boost REQUIRED COMPONENTS system)

add_executable(server server.cpp)
add_executable(client client.cpp)

target_link_libraries(server Boost::system ws2_32)
target_link_libraries(client Boost::system ws2_32)