# MIT License - see LICENSE
#
# Nt Tsn on a Zephyr board: reads the Ethernet controller's PTP clock, runs a QTsnCycleTimer on it, and sends one
# UDP datagram a cycle, with a priority and a transmit timestamp, to a PC that measures when they arrive. Set the
# address of the PC with -DTSN_PEER=<address> (or in src/main.cpp), then build it for the MIMXRT1170-EVKB:
#
#   west build -b mimxrt1170_evk/mimxrt1176/cm7 zephyr/tsn-talker -- -DNT_ROOT=/path/to/Nt -DTSN_PEER=192.168.1.41
#
# On the PC, zephyr/tsn-talker/receiver.py prints the spacing of the datagrams as they arrive.
cmake_minimum_required(VERSION 3.20)

set(NT_ROOT "$ENV{NT_ROOT}" CACHE PATH "A checkout of Nt, used as a Zephyr module")
if(NT_ROOT)
    list(APPEND ZEPHYR_EXTRA_MODULES ${NT_ROOT})
endif()

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(nt_zephyr_tsn_talker LANGUAGES CXX)

set(TSN_PEER "" CACHE STRING "IPv4 address of the PC that receives the datagrams")
target_sources(app PRIVATE src/main.cpp)
if(TSN_PEER)
    target_compile_definitions(app PRIVATE TSN_PEER="${TSN_PEER}")
endif()
target_link_libraries(app PRIVATE Nt::Core Nt::Network Nt::Tsn)
