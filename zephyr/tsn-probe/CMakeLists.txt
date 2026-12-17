# MIT License - see LICENSE
#
# A TSN probe for a Zephyr board: a QTsnDiagnosticsServer on UDP port 47480 that Nt TSN Planner's Diagnostics tab
# (or QTsnDiagnosticsClient) asks to inspect the Ethernet interface and its PTP clock, read gPTP, run cycle tests on
# the board and send a datagram each cycle to the PC. Build it for the MIMXRT1170-EVKB:
#
#   west build -b mimxrt1170_evk@B/mimxrt1176/cm7 zephyr/tsn-probe -- -DNT_ROOT=/path/to/Nt
#
# The console prints the board's address; enter it as the Device in the planner.
cmake_minimum_required(VERSION 3.20)

set(NT_ROOT "$ENV{NT_ROOT}" CACHE PATH "A checkout of Nt, used as a Zephyr module")
if(NT_ROOT)
    list(APPEND ZEPHYR_EXTRA_MODULES ${NT_ROOT})
endif()

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(nt_zephyr_tsn_probe LANGUAGES CXX)

target_sources(app PRIVATE src/main.cpp)
target_link_libraries(app PRIVATE Nt::Core Nt::Network Nt::Tsn)
