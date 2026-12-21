# MIT License - see LICENSE
#
# The weather station of zephyr/weather on Linux: weather shows it in a window, with the live forecast, and
# weather_pictures draws its screens to files, from saved answers of the weather service, and checks them.
#
#   cmake -S zephyr/weather/linux -B build-weather -DNT_ROOT=/path/to/Nt -DCMAKE_PREFIX_PATH=<installed Nt>
#   cmake --build build-weather
#   build-weather/weather
cmake_minimum_required(VERSION 3.20)
project(nt_weather_linux LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(NT_ROOT "$ENV{NT_ROOT}" CACHE PATH "A checkout of Nt, whose Noto Sans draws the text")
find_package(Nt6 6 REQUIRED)
include(../weather.cmake)

add_executable(weather main.cpp ../src/client.cpp)
target_compile_options(weather PRIVATE -Wall -Wextra)
weather_interface(weather)
target_link_libraries(weather PRIVATE Nt6::Widgets Nt6::Network)

add_executable(weather_pictures pictures.cpp)
target_compile_definitions(weather_pictures PRIVATE DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
target_compile_options(weather_pictures PRIVATE -Wall -Wextra)
weather_interface(weather_pictures)
target_link_libraries(weather_pictures PRIVATE Nt6::Core)
enable_testing()
add_test(NAME weather_pictures COMMAND weather_pictures ${CMAKE_CURRENT_BINARY_DIR})
