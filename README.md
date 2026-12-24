<p align="center">
  <img src="widgets/nt-logo.svg" alt="Nt logo" width="128" height="128">
</p>

# nt6-examples

<p align="center"><a href="https://open-nt.github.io/Nt6/"><img src="https://open-nt.github.io/Nt6/badges/version.svg" alt="Nt version"></a></p>

<p align="center">

[![Kellings](https://github.com/open-nt/nt6-examples/actions/workflows/kellings.yml/badge.svg?branch=main)](https://github.com/open-nt/nt6-examples/actions/workflows/kellings.yml)
[![Nt Check](https://github.com/open-nt/Nt6/actions/workflows/check.yml/badge.svg?branch=main)](https://github.com/open-nt/Nt6/actions/workflows/check.yml)
[![Nt Docs](https://github.com/open-nt/Nt6/actions/workflows/docs.yml/badge.svg?branch=main)](https://github.com/open-nt/Nt6/actions/workflows/docs.yml)
[![Ubuntu 24.04](https://github.com/open-nt/Nt6/actions/workflows/ubuntu-24.04.yml/badge.svg?branch=main)](https://github.com/open-nt/Nt6/actions/workflows/ubuntu-24.04.yml)
[![Snap](https://github.com/open-nt/Nt6/actions/workflows/snap.yml/badge.svg?branch=main)](https://github.com/open-nt/Nt6/actions/workflows/snap.yml)
[![Documentation](https://img.shields.io/badge/docs-open--nt.github.io%2FNt6-2b6cb0)](https://open-nt.github.io/Nt6/)

</p>

**[Documentation](https://open-nt.github.io/Nt6/)** ·
[Installing Nt](https://open-nt.github.io/Nt6/install.html) ·
[All examples in the docs](https://open-nt.github.io/Nt6/examples.html) ·
[Nt on GitHub](https://github.com/open-nt) ·
[Snap package](https://snapcraft.io/open-nt6) ·
[MIT License](LICENSE)

C++ example applications for Nt 6, a small MIT-licensed, Qt 6 compatible implementation of a subset of the
Qt 6 API: widgets, signals and slots, `moc`, SVG, charts, OpenGL and Vulkan, QML and scripting, SQL, WebSockets, an
HTTP server, D-Bus, serial port, GPIO, gamepads, glTF, multimedia and FM sound, a platform game and a path tracer,
set up to build with CMake against an installed Nt. The guides at <https://open-nt.github.io/Nt6/> walk through
most of them.

## Documentation

Every example has a page at <https://open-nt.github.io/nt6-examples/>, and Kellings can be played there in the browser
at <https://open-nt.github.io/nt6-examples/kellings/>. A page is the NDoc comment (`/*! \page ... */`) at the top of
the example's main source file; `docs/index.h` is the landing page and `docs/ndoc.conf` the configuration. Class
names link to the reference documentation of Nt. To build the site, with the `ndoc` of Nt (`tools/ndoc` of
[Nt6](https://github.com/open-nt/Nt6)):

```sh
ndoc --strict docs/ndoc.conf      # writes build/docs; open build/docs/index.html
```

A new example gets a page the same way, and a line in `docs/index.h`. `.github/workflows/pages.yml` checks the
documentation on every pull request and publishes it, with Kellings, from `main`.

## Building

Install Nt, for instance from the snap, and the packages its static libraries link against:

```sh
sudo snap install open-nt6
sudo apt install cmake g++ libssl-dev libfreetype-dev libfontconfig-dev libxcb1-dev
```

Then build and test everything:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

The snap's location, `/snap/open-nt6/current/usr`, is searched by default. For an Nt that is installed
elsewhere, pass `-DCMAKE_PREFIX_PATH=<prefix>`.

`hello/`, `signals/`, `widgets/`, `designer/` and `linguist/` are also projects of their own, for example
`cmake -S hello -B build-hello && cmake --build build-hello`.

## Examples

| Directory     | Program                                      | Shows                                                         | Guide |
|---------------|----------------------------------------------|---------------------------------------------------------------|---|
| `hello/`      | `hello`                                      | A `QCoreApplication` and a timer                              |  |
| `signals/`    | `signals`                                    | The signal and slot patterns of the "Signals and Slots" guide |  |
| `moc/`        | `moc_example`                                | `Q_OBJECT` classes processed by `ntmoc`, as with automoc      |  |
| `test/`       | `tst_counter`                                | A test written with Nt Test                                   |  |
| `gui/`        | `hello_window`, `painting`, `painter_bench`  | A window painted with `QPainter`, the scenes of the painting guide, a benchmark | [Using Nt GUI](https://open-nt.github.io/Nt6/nt-gui.html) |
| `widgets/`    | `hello_widgets`, `gallery`, `render_widgets`, `render_material` | A form, a tour of the widgets, and widgets rendered to PNG, also in the Material 3 style | [Using Nt Widgets](https://open-nt.github.io/Nt6/nt-widgets.html) |
| `designer/`   | `designer_form`, `designer_loader`           | A dialog drawn in `ntdesigner`: compiled in with `ntuic`, and loaded at run time with `QUiLoader` | [Using Nt Designer](https://open-nt.github.io/Nt6/nt-designer.html) |
| `linguist/`   | `notes`                                      | A window translated into German and French with `ntlupdate`, `ntlrelease` and `ntlinguist`, switching language as it runs | [Using Nt Linguist](https://open-nt.github.io/Nt6/nt-linguist.html) |
| `svg/`        | `svg_viewer`                                 | Showing and converting an SVG file                            | [Using Nt SVG](https://open-nt.github.io/Nt6/nt-svg.html) |
| `printsupport/` | `print_preview`                            | Printing, previewing and writing PDF with Nt Print Support    | [Using Nt Print Support](https://open-nt.github.io/Nt6/nt-printsupport.html) |
| `opengl/`     | `glwindow`                                   | A window rendered with OpenGL and `QPainter`                  | [Using Nt OpenGL](https://open-nt.github.io/Nt6/nt-opengl.html) |
| `vulkan/`     | `rtriangle`                                  | A triangle traced with the Vulkan ray tracing pipeline        | [Using Nt Vulkan](https://open-nt.github.io/Nt6/nt-vulkan.html) |
| `location/`   | `vehicle_map`                                | A vehicle followed on a map in QML: `PositionSource` replays a recorded NMEA drive, `MapView` shows OpenStreetMap tiles with the vehicle, its trail, a checkpoint and a no-go area, and `SatelliteSource` counts the satellites; needs an Nt with the QtLocation QML module | [Using Nt Location](https://open-nt.github.io/Nt6/nt-location.html) |
| `quick3d/`    | `vehicle_view`                               | A 3D view of a vehicle in QML: built-in meshes, lights, a camera turned by dragging, and a tap that picks a part | [Using Nt Quick 3D](https://open-nt.github.io/Nt6/nt-quick3d.html) |
| `charts/`     | `chart_dashboard`, `render_charts`           | A live dashboard of charts, and the pictures of the charts guide | [Using Nt Charts](https://open-nt.github.io/Nt6/nt-charts.html) |
| `qml/`        | `hello_qml`, `js_scripting`                  | A QML document with a C++ type, and scripting with `QJSEngine` | [Using Nt Qml](https://open-nt.github.io/Nt6/nt-qml.html) |
| `quick/`      | `alarm_list`, `crew_panel`, `gauge`, `quick_gallery`, `quick_graphs`, `quick_effects`, `quick_camera`, `quick_richtext`, `render_quick` | A vehicle alarm list in QML: a `ListView` of a `ListModel` that C++ adds to; a crew panel of Qt Quick Controls with menus, a drawer and a swipe view; a vehicle speed gauge and compass rose drawn with Qt Quick Shapes and `Canvas`; with Nt 6.4, a gallery of controls, live graphs, particles and effects, and the pictures of the Nt Quick guide; a camera viewfinder with the QtMultimedia QML module; and a mission log edited as rich text in a `TextEdit` and formatted from C++ with `QTextCursor` | [Using Nt Quick](https://open-nt.github.io/Nt6/nt-quick.html) |
| `sql/`        | `contacts`                                   | An address book in an SQLite database                         | [Using Nt SQL](https://open-nt.github.io/Nt6/nt-sql.html) |
| `serialport/` | `serialterm`                                 | A serial terminal                                             |  |
| `serialbus/`  | `can_modbus_gateway`                         | CAN signals from a DBC file served over Modbus TCP            | [Using Nt SerialBus](https://open-nt.github.io/Nt6/nt-serialbus.html) |
| `bluetooth/`  | `btscan`                                     | The Bluetooth devices nearby, classic and Low Energy, the services of a classic device, and the battery level of a Low Energy device (Nt after 6.4, Linux with BlueZ) | [Using Nt Bluetooth](https://open-nt.github.io/Nt6/nt-bluetooth.html) |
| `websockets/` | `websocket_echo`                             | A WebSocket echo server and client                            |  |
| `httpserver/` | `hello_server`                               | A small web service                                           |  |
| `grpc/`       | `grpc_greeter`                               | A gRPC client generated from a `.proto` file, for the Greeter of gRPC's examples | [Using Nt GRPC](https://open-nt.github.io/Nt6/nt-grpc.html) |
| `remoteobjects/` | `thermostat_server`, `thermostat_client`, `remoteobjects_selftest` | A thermostat shared with Nt Remote Objects and followed through a replica generated from a `.rep` file | [Using Nt Remote Objects](https://open-nt.github.io/Nt6/nt-remoteobjects.html) |
| `statemachine/` | `statemachine_trafficlight`, `scxml_trafficlight` | A traffic light run by a QStateMachine, and the same light in SCXML read by QScxmlStateMachine | [Using Nt State Machine and Nt SCXML](https://open-nt.github.io/Nt6/nt-statemachine.html) |
| `network/`    | `dtls_telemetry`, `network_status`, `web_client` | Vehicle readings sent to a base station over DTLS with `QDtls`, whether the machine is online and through what, with `QNetworkInformation` (Nt after 6.3), and a web client with a disk cache, saved cookies, proxies, multipart uploads and DNS lookups (Nt after 6.4) |  |
| `dbus/`       | `dbus_clock`                                 | A clock on the D-Bus session bus                              |  |
| `gpio/`       | `ptt`                                        | A push-to-talk switch on a GPIO line                          |  |
| `zephyr/displays/` | `nt_displays`                          | A GPIO-button menu on an SSD1322 OLED, an HD44780 LCD; Zephyr or Linux (ntdisplayemu) | [Nt on Zephyr](https://open-nt.github.io/Nt6/nt-zephyr.html) |
| `gamepad/`    | `gamepadinfo`                                | What the gamepads do                                          |  |
| `gltf/`       | `gltfinfo`                                   | What a glTF file holds                                        | [Using Nt glTF](https://open-nt.github.io/Nt6/nt-gltf.html) |
| `multimedia/` | `audiodevices`, `audioplayer`, `decoder`, `recorder`, `camera`, `viewfinder` | Audio devices and playback, decoding, recording, the camera |  |
| `fm/`         | `fmplay`, `fmqml`                            | FM sound effects and chip music, from C++ and from QML        | [Using Nt FM](https://open-nt.github.io/Nt6/nt-fm.html) |
| `zephyr/`     | `hello`, `qemu`                              | Nt Core and Nt Network on Zephyr, built with west (see below) | [Nt on Zephyr](https://open-nt.github.io/Nt6/nt-zephyr.html) |
| `zephyr/tsn/` | `nt_zephyr_tsn`                              | Nt Tsn on Zephyr: PTP clock, cycle timer, launch-time UDP, driver offloads; prints PASS | [Using Nt Tsn](https://open-nt.github.io/Nt6/nt-tsn.html) |
| `zephyr/tsn-talker/` | `nt_zephyr_tsn_talker`                | Nt Tsn on a board: the PTP clock, gPTP, a 1 ms cycle timer and a datagram each cycle to a PC (`receiver.py`) | [Using Nt Tsn](https://open-nt.github.io/Nt6/nt-tsn.html) |
| `zephyr/tsn-probe/` | `nt_zephyr_tsn_probe`                  | A TSN probe for Nt TSN Planner's Diagnostics tab: a `QTsnDiagnosticsServer` on UDP port 47480 | [Using Nt TSN Planner](https://open-nt.github.io/Nt6/nttsnplanner.html) |
| `zephyr/weather/` | `nt_zephyr_weather`                      | One GUI on Linux and on a board's touch panel: QML on Nt Quick Ultralite, a live forecast with Nt Network, a location to search for | [Nt Quick Ultralite](https://open-nt.github.io/Nt6/nt-quick-ultralite.html) |
| `platformer/` | `mochimaru`, `sprite_sheet`                  | A platform game: Nt Gamepad, Nt FM sound, a MIDI soundtrack and an OpenGL window |  |
| `kellings/`   | `kellings`, `kellings_solve`                 | A puzzle game after Lemmings, for the desktop with Nt and for the browser with WebAssembly | [Nt on the Web](https://open-nt.github.io/Nt6/nt-wasm.html) |
| `raytracing/` | `pathtracer`                                 | A path tracer on the Vulkan ray tracing pipeline in a `QVulkanWindow`, with the RTX extensions | [Using Nt Vulkan](https://open-nt.github.io/Nt6/nt-vulkan.html) |

Without a display, run the graphical examples with `-platform offscreen`.

Programs that need a module the installed Nt was built without (Vulkan, Multimedia, ...) are left out with a message at
configure time. `render_widgets`, `render_material`, `render_charts`, `render_quick` and `painting --write` render the pictures of Nt's documentation:
run them with the `doc/images` directory of a checkout of Nt as the argument.

## Zephyr

`zephyr/hello` is a Zephyr application that uses Nt Core and Nt Network (a timer and a TCP echo server), and
`zephyr/qemu` a self-checking one that serves a web page with its results. It runs on an emulated board or on an
NXP i.MX RT1170 EVK. They are built with west in a Zephyr workspace; this repository is not one, so name a checkout of
Nt as a module:

```sh
west build -b mimxrt1170_evk/mimxrt1176/cm7 zephyr/hello -- -DNT_ROOT=/path/to/Nt
west build -b mps2/an385 zephyr/qemu -t run -- -DNT_ROOT=/path/to/Nt
west build -b mimxrt1170_evk/mimxrt1176/cm7 zephyr/qemu -- -DNT_ROOT=/path/to/Nt
west build -b mps2/an385 zephyr/tsn -t run -- -DNT_ROOT=/path/to/Nt
west build -b mimxrt1170_evk/mimxrt1176/cm7 zephyr/tsn -- -DNT_ROOT=/path/to/Nt
```

On the RT1170 EVK, set the boot switch SW1 to `0001b` and flash with `west flash` (the NXP LinkServer runner), then
set SW1 to `0010b`, connect the Ethernet port to your network and reset the board. The board takes an address from DHCP
and prints the address of its web page on the serial console (115200 baud, the on-board debugger's USB port):

```
Nt 6.0.6 on Zephyr
  web page on port 8080
  web page at http://192.168.1.87:8080/
```

Open that address in a browser, or fetch the results as JSON from `/api/status`. The settings for the board are in
`zephyr/qemu/boards/mimxrt1170_evk_mimxrt1176_cm7.conf`; the TLS checks are left out on that board for now.
Known problem: several requests at once with large headers, as a browser sends them with its cookies, make the board
stop answering on the network. The receive ring of the Ethernet controller then holds frames that Zephyr's ENET driver
never reads. One request after another works, and the same sample runs reliably under QEMU.
Under QEMU the page is at `http://127.0.0.1:8080/` when QEMU forwards the port (see the guide).

The guide [Nt on Zephyr](https://open-nt.github.io/Nt6/nt-zephyr.html) has the details.

## Weather: one GUI on Linux and Zephyr

<p align="center">
  <img src="zephyr/weather/screenshots/linux.png" alt="The weather station in a window on Linux: Brisbane, 23 degrees, partly cloudy, the next hours and the week" width="240">
  <img src="zephyr/weather/screenshots/search.png" alt="Setting the location: the places found for Toowo, over an on-screen keyboard" width="240">
  <img src="zephyr/weather/screenshots/night.png" alt="The forecast at night, in dark colors" width="240">
</p>

`zephyr/weather` shows how to write a GUI once with Nt and run it on a desktop and on a microcontroller. The QML, the
network code and the saved settings are the same files on both; each system has only a short `main()` of its own:

| | Linux | Zephyr, on the MIMXRT1170-EVKB |
| --- | --- | --- |
| Interface | Nt Quick Ultralite, shown in an Nt Widgets window | Nt Quick Ultralite, on the RK055HDMIPI4MA0 panel |
| Input | The mouse | The touch screen |
| Forecast | `QNetworkAccessManager` and `QJsonDocument` | The same |
| Location | `QSettings`, in `~/.config` | `QSettings`, in flash (LittleFS) |
| `main()` | `linux/main.cpp` | `src/main.cpp` |

```sh
# Linux
cmake -S zephyr/weather/linux -B build-weather -DNT_ROOT=/path/to/Nt -DCMAKE_PREFIX_PATH=/path/to/installed/Nt
cmake --build build-weather && build-weather/weather

# Zephyr
west build -b mimxrt1170_evk@B/mimxrt1176/cm7 --shield rk055hdmipi4ma0 zephyr/weather -- \
    -DNT_ROOT=/path/to/Nt -DNT_QMLTOCPP=/path/to/Nt/build/ntqmltocpp
```

On an embedded target, it looks like this: the NXP i.MX RT1170 developer kit (MIMXRT1170-EVKB) with its touch display,
running the program on Zephyr.

<p align="center"><img src="images/Zephyr_IMX_RT1170.jpeg" alt="The weather station on an NXP i.MX RT1170 developer kit: the board, with its Ethernet cable, and the touch display beside it showing the forecast for Brisbane" width="640"></p>

It starts in Brisbane; touch the name of the place to choose another. See [zephyr/weather](zephyr/weather/README.md).

## Kellings

<p align="center"><img src="kellings/kellings.png" alt="Kellings: the title screen, Kelly in a polka-dot cocktail dress with a pink cocktail in front of an outback sunset" width="640"></p>

`kellings/` is a puzzle game after *Lemmings*. A mob of Kellys walks straight ahead until you hand out skills: Croc
Grip, Brolly Glide, Bubbly Pop, Oi! Stop, Crate Stacker, Bat Basher, Opal Miner and Fossicker. There are twelve
scrolling levels across the outback and Brisbane, all pixel terrain that can be dug, bashed, mined and built on. The game is a small C++
core with one Nt front end (a `QRasterWindow`): `build/kellings` for the desktop, with Nt FM sound effects and
`QSettings`, and a WebAssembly build for the browser on Nt's `wasm` platform:

```sh
emcmake cmake -S kellings -B build-web -DKELLINGS_NT_SOURCE=$PWD/../Nt6 && cmake --build build-web
python3 -m http.server -d build-web      # then open http://localhost:8000/
```

`kellings_solve` plays every level with its demo solution as a test. [kellings/README.md](kellings/README.md) has the
controls and how levels are made.

## Mochimaru no Daibouken

<p align="center"><img src="platformer/mochimaru.png" alt="Mochimaru no Daibouken: the bunny in 1-2 Bamboo Grove, with a pipe, coins, bricks and a few enemies" width="640"></p>

`platformer/` is a small, cute platform game. Run `build/mochimaru`, or `build/mochimaru song.mid` (several
files, or a directory of them, work too) to play with your own MIDI soundtrack. The sound effects and the
soundtrack come from the FM synthesizer of Nt FM; the controls come from Nt Gamepad.

| Action        | Gamepad                | Keyboard          |
|---------------|------------------------|-------------------|---|
| Move          | D-pad or left stick    | Arrows or WASD    |
| Jump          | A                      | Space, Z or Up    |
| Run           | X or B                 | X or Shift        |
| Pause / start | Start                  | Esc or Enter      |
| Music on/off  | Select                 | M                 |
| Next song     | Y                      | N                 |
| Fullscreen    |                        | Alt+Enter or F11  |
| Quit          |                        | Q on the pause screen |

The pixel art is text, in `platformer/sprites.h`; `sprite_sheet` draws all of it on one sheet for review.
`mochimaru --export-song tune.mid` writes the built-in tune, as a starting point for your own.

## Path tracer

<p align="center"><img src="raytracing/pathtracer.png" alt="The path tracer: spheres of glass, metal and color on a checkered floor" width="640"></p>
<p align="center"><em>Real-time ray tracing with <code>pathtracer</code>: an Nt-only feature, with no Qt 6 counterpart in <code>qt/</code>.</em></p>

`raytracing/` renders a scene of spheres and boxes with a progressive path tracer that runs on the ray tracing
pipeline of Vulkan (`VK_KHR_ray_tracing_pipeline`) in a `QVulkanWindow`, built the way an RTX game pipeline is:
a few paths per pixel per frame, as many as keep about 90 frames per second, up to 16 bounces; the direct light
chosen by resampled importance sampling (the first stage of ReSTIR: eight candidate lights per hit, one shadow ray);
each pixel's history reprojected through the motion of the camera and of the objects; and an à-trous wavelet
denoiser over the light alone, separated from the surface colour and guided by instance, normal, depth and sample
count, so that the picture is smooth while everything moves and converges exactly, unfiltered, when it rests. Mirrors,
glass and lights are not filtered, so they keep some grain in motion. Run `build/pathtracer`, or `build/pathtracer --fly` to let the camera
circle the scene; `pathtracer --devices` lists the GPUs and `--device N` picks one (by default the first discrete GPU
with ray tracing), `--spp N` fixes the paths per pixel, `--history N` the frames a moving pixel remembers (48 by default),
`--candidates N` the light candidates per hit, `--no-denoise` skips the filter, `--dlss` uses DLSS Ray Reconstruction
(see below), `--scale F` the rendered size over
the window's (by default the rendering stays near 1080p and is upscaled to the window), `--vsync` holds the frames to
the display's rate, `--still`
starts with the scene at rest so the image converges, `--screenshot out.png` saves the picture when `--frames N` are
done, and `--validate` enables the validation layer. It needs a GPU with ray tracing (NVIDIA RTX,
AMD RDNA 2 or later, Intel Arc), or Mesa's `lavapipe` for a slow software run, and an Nt built with the Vulkan
headers. On a GeForce RTX 5070 Ti Laptop GPU it traces about 1.7 billion paths per second at 2560x1440 with 6
bounces, and the picture above converged in a few seconds.

Beyond the core extensions it shows what an RTX GPU adds:

- **Shader execution reordering** (`VK_NV_ray_tracing_invocation_reorder`, Ada and Blackwell): the threads of a wave
  are regrouped by the material they hit before the hit shaders run. Press R to switch it on and off and watch the
  frame rate in the title; the picture does not change.
- **Ray tracing position fetch** (`VK_KHR_ray_tracing_position_fetch`): the closest-hit shader reads the vertices of
  the triangle it hit from the acceleration structure, so the meshes bind no vertex buffers.
- **Procedural geometry**: the spheres are analytic, intersected by an intersection shader, and perfectly round at any
  distance; the boxes and the floor are triangles.
- **DLSS Ray Reconstruction** (opt-in, NVIDIA RTX): one path per pixel, with its albedo, normal, roughness, depth and
  motion vector guides and a sub-pixel jitter, is denoised and upscaled to the window by NVIDIA's DLSS instead of by
  the history and the filter. The DLSS SDK is proprietary and not part of this repository: clone
  [NVIDIA/DLSS](https://github.com/NVIDIA/DLSS) (its licence applies) and configure with `-DDLSS_SDK=<that checkout>`.
  Then `--dlss`, or the N key, turns it on and off.
- **A top level rebuilt every frame** while the scene moves, and shadow rays nested in the hit shaders for the
  direct light.

The window title shows the GPU, the resolution, the frame rate, the paths per pixel and per second, the bounces, the
reordering state, whether the denoiser or DLSS Ray Reconstruction is on, and the sample count once the image converges.

**DLSS Ray Reconstruction** is an opt-in build for NVIDIA RTX GPUs. NVIDIA's DLSS SDK is proprietary and is not
part of this repository: clone https://github.com/NVIDIA/DLSS (its licence applies, and its libraries must not be
redistributed) and configure with `cmake -S . -B build -DDLSS_SDK=<that checkout>`. Then `pathtracer --dlss`, or the
N key, hands each frame to DLSS: one path per pixel at the size DLSS asks for (its Balanced mode), with its guides
(diffuse and specular albedo, normals, roughness, linear depth, motion vectors) and a Halton sub-pixel jitter, and DLSS
denoises and upscales to the window in place of the history and the à-trous filter. `--dlss-mode` picks
`performance`, `balanced` (the default), `quality` or `dlaa` (native resolution, denoising only), and `--spp N` gives
DLSS several paths per pixel for a cleaner input. Without the SDK, or on a GPU
without it, the option is ignored.

A fly-through video is rendered offline, one frame at a time, with `pathtracer --record out --seconds 30`: the scene
and the camera step by the video's frame time, each frame converges over 128 paths per pixel (`--passes` times
`--spp`) before it is saved as a PNG, and ffmpeg, if installed, encodes `out/flythrough.mp4` at `--fps` (30). Use
`--size 960x540` for 1080p on a HiDPI screen, `--no-denoise` for pure path tracing.

| Action                | Control                      |
|-----------------------|------------------------------|
| Orbit the camera      | Drag with the left button    |
| Zoom                  | Mouse wheel                  |
| Pause / resume motion | Space (paused, the image converges) |
| Fly around            | F, or start with `--fly`     |
| Reordering on/off     | R                            |
| Denoiser on/off       | D                            |
| DLSS ray reconstruction | N (SDK build, RTX GPU)     |
| DLSS Ray Reconstruction on/off | N (when built with the DLSS SDK) |
| More / fewer bounces  | + / -                        |
| Screenshot (PNG)      | S                            |
| Quit                  | Q or Esc                     |

## Comparing with Qt 6

`qt/` builds `hello_widgets` and `gallery` against Qt 6 from the same sources. It needs Qt 6 and is a
separate project:

```sh
cmake -S qt -B build-qt && cmake --build build-qt
```

## License

MIT; see [LICENSE](LICENSE).
