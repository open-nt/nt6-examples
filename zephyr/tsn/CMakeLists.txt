# MIT License - see LICENSE
#
# Nt Tsn on Zephyr: a self-checking application for time-sensitive networking that runs on an emulated board or on
# an NXP i.MX RT1170 EVK, where gPTP keeps the Ethernet controller's PTP clock in step with the network. Build and
# run it with west:
#
#   west build -b mps2/an385 zephyr/tsn -t run -- -DNT_ROOT=/path/to/Nt
#   west build -b mimxrt1170_evk/mimxrt1176/cm7 zephyr/tsn -- -DNT_ROOT=/path/to/Nt
cmake_minimum_required(VERSION 3.20)

# This repository is not a west workspace, so Nt is named as a module: pass -DNT_ROOT=<a checkout of Nt>
# (or set NT_ROOT in the environment). An application of its own lists Nt in its west manifest instead,
# and needs none of these lines.
set(NT_ROOT "$ENV{NT_ROOT}" CACHE PATH "A checkout of Nt, used as a Zephyr module")
if(NT_ROOT)
    list(APPEND ZEPHYR_EXTRA_MODULES ${NT_ROOT})
endif()

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(nt_zephyr_tsn LANGUAGES CXX)

target_sources(app PRIVATE src/main.cpp)
target_link_libraries(app PRIVATE Nt::Core Nt::Network Nt::Tsn)
