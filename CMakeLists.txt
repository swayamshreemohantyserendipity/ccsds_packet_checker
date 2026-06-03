cmake_minimum_required(VERSION 3.10)
project(CCSDSPacketChecker)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(include)

add_executable(ccsds_packet_checker
    src/main.cpp
    src/CCSDSPacketValidator.cpp
    src/Crc16Ccitt.cpp
)
