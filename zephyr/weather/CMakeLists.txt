# MIT License - see LICENSE
#
# A weather station on the touch panel of a board: QML on Nt Quick Ultralite, and Nt Network for the forecast. Build it
# for the MIMXRT1170-EVKB with the RK055HDMIPI4MA0 panel, naming the ntqmltocpp of a native build of Nt:
#
#   west build -b mimxrt1170_evk@B/mimxrt1176/cm7 --shield rk055hdmipi4ma0 zephyr/weather -- \
#       -DNT_ROOT=/path/to/Nt -DNT_QMLTOCPP=/path/to/Nt/build/ntqmltocpp
#
# linux/ builds the same program for the desktop.
cmake_minimum_required(VERSION 3.20)

set(NT_ROOT "$ENV{NT_ROOT}" CACHE PATH "A checkout of Nt, used as a Zephyr module")
if(NT_ROOT)
    list(APPEND ZEPHYR_EXTRA_MODULES ${NT_ROOT})
endif()

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(nt_zephyr_weather LANGUAGES C CXX)

target_sources(app PRIVATE src/main.cpp src/client.cpp)
include(weather.cmake)
weather_interface(app)
target_link_libraries(app PRIVATE Nt::Core Nt::Network)
