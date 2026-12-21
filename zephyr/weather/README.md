# Weather station

One GUI on Linux and on Zephyr: a forecast in a window on the desktop, and on the touch panel of a board. The interface is QML, compiled to C++ for Nt Quick Ultralite; the data comes
from [Open-Meteo](https://open-meteo.com) (CC BY 4.0, free for non-commercial use, no key) with Nt Network.

| Linux | The screen of the panel | Setting the location |
| --- | --- | --- |
| ![The forecast in a window](screenshots/linux.png) | ![The forecast for Brisbane](screenshots/brisbane.png) | ![Searching for a place](screenshots/search.png) |

The last two are drawn on the PC by `weather_pictures`, at the size and in the colors of the panel.

It starts in Brisbane. Touch the name of the place to choose another: type two letters or more, and touch a result. The
board keeps the choice in flash. The forecast is fetched again every 15 minutes, or when the time at the top right is
touched. Without a network the last forecast stays, and the program tries again every 10 seconds.

## On the board

![The weather station on an NXP i.MX RT1170 developer kit: the board, with its Ethernet cable, and the touch display beside it showing the forecast for Brisbane](../../images/Zephyr_IMX_RT1170.jpeg)

For the MIMXRT1170-EVKB (revision B) with the RK055HDMIPI4MA0 panel, and a network cable with DHCP in the 100 Mbit/s
Ethernet port:

```sh
west build -b mimxrt1170_evk@B/mimxrt1176/cm7 --shield rk055hdmipi4ma0 zephyr/weather -- \
    -DNT_ROOT=/path/to/Nt -DNT_QMLTOCPP=/path/to/Nt/build/ntqmltocpp
west flash -r linkserver
```

Flashing takes a few minutes: the fonts and icons make the program 6 MB. The console (115200 baud) prints each forecast.

Without a router at hand, a Linux PC can share its own connection through its Ethernet port, until it restarts:

```sh
nmcli connection add save no type ethernet ifname <port> con-name weather-share autoconnect no ipv4.method shared
nmcli connection up weather-share
```

The board has a socket for a wireless M.2 card but no radio of its own, and Zephyr has no Wi-Fi support for that socket
on this board.

The place and its name go to Open-Meteo over plain HTTP, so anyone on the way can read them.

## On Linux

`linux/` builds the same program for the desktop. `weather` runs it in a window, where the mouse is the finger:

```sh
cmake -S zephyr/weather/linux -B build-weather -DNT_ROOT=/path/to/Nt -DCMAKE_PREFIX_PATH=/path/to/installed/Nt
cmake --build build-weather
build-weather/weather
```

`weather_pictures <directory>` needs no display or network: it draws the screens from saved forecasts, and checks them.

## Files

| File | |
| --- | --- |
| `qml/` | The screens: the forecast, and the page that sets the location with its keyboard |
| `src/main.cpp`, `linux/main.cpp` | What differs: `main()` on the board, and on the desktop with its window |
| `src/weather.h` | The properties, functions and models that QML uses |
| `src/client.cpp` | The network thread, and the saved location |
| `src/forecast.cpp` | Reads the JSON of the service |
| `icons/make-icons.sh` | Draws the icons |
