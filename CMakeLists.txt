cmake_minimum_required(VERSION 3.10)
project(Arachne LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(arachne
    src/main.cpp
    src/tap.cpp
    src/arp.cpp
    src/ip.cpp
    src/icmp.cpp
    src/utils.cpp
)

target_link_libraries(arachne pthread)
