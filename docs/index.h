// MIT License - see LICENSE
//
// The landing page of the documentation of the examples, and the pages it links to that belong to no single example.
// This file holds only documentation comments and is not compiled.

/*!
    \page index.html
    \title Nt Examples

    \image banner.png Nt examples

    Every program here is written against the Qt 6 API and built with \l{https://open-nt.github.io/Nt6/}{Nt}. Each
    page says what the program shows, how to build and run it, and which classes it uses; the class names link to
    the reference documentation of Nt. The sources are in \l{https://github.com/open-nt/nt6-examples}{nt6-examples}.

    \l{https://open-nt.github.io/nt6-examples/kellings/}{Play Kellings in your browser}: a puzzle game after
    Lemmings, running on the WebAssembly platform of Nt.

    \section1 Getting started

    \table
    \row \li \l{Hello} \li The smallest program: a QCoreApplication, a timer and a signal
    \row \li \l{Signals and Slots} \li The patterns of the guide of the same name, checked as it runs
    \row \li \l{Moc} \li Signals written by ntmoc, as with CMAKE_AUTOMOC
    \row \li \l{Unit Test} \li Nt Test: QTest, QSignalSpy and data-driven tests
    \row \li \l{Building the examples} \li Building them all against an installed Nt
    \endtable

    \section1 Windows and painting

    \table
    \row \li \l{Hello Window} \li A QRasterWindow painted with QPainter
    \row \li \l{Painting} \li Paths, gradients, pens and transformations, in software or with OpenGL
    \row \li \l{Painter Benchmark} \li Frame rates of QPainter scenes, raster or OpenGL
    \row \li \l{SVG Viewer} \li Shows SVG files and paints into one with QSvgGenerator
    \row \li \l{Chart Dashboard} \li Four live charts with Nt Charts
    \endtable

    \section1 Nt Quick

    \table
    \row \li \l{Alarm List} \li A ListView of a ListModel that C++ adds to
    \row \li \l{Crew Panel} \li Menus, a drawer, a swipe view, dials and sliders
    \row \li \l{Quick Gallery} \li The controls of Qt Quick Controls in one window
    \row \li \l{Quick Graphs} \li Live graphs in QML with QtGraphs, light and dark
    \row \li \l{Quick Effects} \li Particles, a timeline and image effects
    \row \li \l{Vehicle Map} \li A recorded drive followed on a map, with PositionSource and MapView
    \endtable

    \section1 Widgets

    \table
    \row \li \l{Hello Widgets} \li One of every widget, on the pages of a tab widget
    \row \li \l{Widget Gallery} \li Layouts, custom widgets, palettes and a dark theme
    \row \li \l{All Widgets} \li Every widget, in every style and color scheme
    \row \li \l{Rendering the Widget Pictures} \li The pictures of the widget reference, rendered offscreen
    \row \li \l{Rendering Material 3 Expressive} \li The pictures of the Material 3 Expressive style
    \row \li \l{Rendering NtAdwaita and Fusion} \li The pictures of the NtAdwaita and Fusion styles
    \row \li \l{Rendering the Chart Pictures} \li The pictures of the Nt Charts reference
    \endtable

    \section1 Games

    \table
    \row \li \l{Kellings} \li A puzzle game after Lemmings, on the desktop and in the browser
    \row \li \l{Mochimaru no Daibouken} \li A platform game with gamepad controls and an FM soundtrack
    \row \li \l{Mochimaru Sprite Sheet} \li The pixel art of the platform game on one sheet
    \endtable

    \section1 3D graphics

    \table
    \row \li \l{OpenGL Window} \li A QOpenGLWindow with QPainter on top, with or without vsync
    \row \li \l{Ray Traced Triangle} \li Hardware ray tracing in a QVulkanWindow
    \row \li \l{Path Tracer} \li A progressive path tracer on the Vulkan ray tracing pipeline
    \row \li \l{glTF Info} \li What a glTF 2.0 file holds, with Nt glTF
    \endtable

    \section1 Sound, cameras and gamepads

    \table
    \row \li \l{FM Sound Effects} \li Generates, plays and renders FM sound effects with Nt FM
    \row \li \l{FM Sound from QML} \li Sound effects, a jingle and chip music from a QML document
    \row \li \l{Audio Devices} \li Lists the audio devices and plays a tone through a QAudioSink
    \row \li \l{Audio Player} \li QMediaPlayer and QSoundEffect
    \row \li \l{Audio Recorder} \li Records the microphone to a WAV file
    \row \li \l{Audio Decoder} \li Decodes a WAV file for a speech recogniser
    \row \li \l{Camera} \li Lists the cameras, streams and saves a picture
    \row \li \l{Viewfinder} \li The camera in a window
    \row \li \l{Gamepad Info} \li Buttons, sticks, triggers and rumble with Nt Gamepad
    \endtable

    \section1 QML, data and networking

    \table
    \row \li \l{Hello QML} \li A QML document driving a C++ object
    \row \li \l{Gauge} \li A speed gauge and compass rose drawn with Qt Quick Shapes and Canvas
    \row \li \l{Scripting with QJSEngine} \li Scripts that use a QObject's properties, methods and signals
    \row \li \l{Vehicle View} \li A 3D view of a vehicle with Nt Quick 3D: lights, a turning camera and picking
    \row \li \l{Contacts} \li An address book in SQLite with Nt SQL
    \row \li \l{WebSocket Echo} \li A WebSocket server and client
    \row \li \l{Web Client} \li Downloads with a disk cache, saved cookies and a proxy, uploads and DNS lookups
    \row \li \l{Hello Server} \li A small web service with Nt HTTP Server
    \row \li \l{Comms Chat} \li A chat on the local network with Nt Comms
    \row \li \l{D-Bus Clock} \li A service on the session bus and its client
    \endtable

    \section1 Hardware

    \table
    \row \li \l{Serial Terminal} \li A terminal on a serial port
    \row \li \l{CAN to Modbus Gateway} \li Signals of a CAN bus, decoded with a DBC file, served over Modbus TCP
    \row \li \l{Push to Talk} \li A switch and an LED on GPIO lines
    \endtable

    \section1 Android

    \table
    \row \li \l{Android examples} \li Building Qt 6 projects into APKs with Nt
    \row \li \l{Hello Android} \li A widgets application with no Android-specific code
    \row \li \l{OpenGL Widget on Android} \li A QOpenGLWidget under ordinary widgets
    \row \li \l{Multitouch} \li Touch points and pinch distances
    \row \li \l{Vulkan Window} \li A QVulkanWindow that clears with time-varying colours
    \row \li \l{Material 3 Expressive} \li Every widget in the Material 3 Expressive style
    \endtable

    \section1 Zephyr

    \table
    \row \li \l{Zephyr examples} \li Building for microcontrollers with west
    \row \li \l{Zephyr: Hello} \li A timer and a TCP echo server on one event loop
    \row \li \l{Zephyr: Self-Test under QEMU} \li Checks Nt on an emulated board and serves its results
    \row \li \l{Zephyr: GPIO} \li LEDs and a button
    \row \li \l{Zephyr: CAN} \li Frames through the CAN controller in loopback
    \row \li \l{Zephyr: Serial Port} \li A UART in loopback
    \row \li \l{Zephyr: Sensors} \li Readings of the sensors in the devicetree
    \row \li \l{Zephyr: MQTT} \li Publishes and subscribes on an MQTT broker
    \row \li \l{Zephyr: Firmware Update} \li Updates over the network with MCUboot and a watchdog
    \row \li \l{Zephyr: Displays} \li A menu on an OLED and a character LCD
    \row \li \l{Zephyr: FM Sound} \li Nt FM on a microcontroller
    \row \li \l{Zephyr: Headset} \li A headset on the audio codec
    \endtable
*/

/*!
    \page building.html
    \title Building the examples
    \brief Building all the examples against an installed Nt, such as the snap.

    The top-level CMake project builds every example against an installed Nt. With the snap
    (\c{sudo snap install open-nt6}) it finds Nt by itself:

    \badcode
    git clone https://github.com/open-nt/nt6-examples
    cd nt6-examples
    cmake -S . -B build
    cmake --build build
    ctest --test-dir build
    \endcode

    For another installation, pass its prefix: \c{-DCMAKE_PREFIX_PATH=/usr} for the packages, or the prefix that
    \c{cmake --install} of Nt used. An example that needs a module the installed Nt was built without (Vulkan,
    Multimedia, ...) is left out with a message.

    The projects link the Nt libraries as \c{Nt6::Core}, \c{Nt6::Widgets} and so on. \c{hello/}, \c{signals/},
    \c{widgets/} and \c{kellings/} are also projects of their own, and \c{qt/} builds the widget examples against
    Qt 6 instead, to compare the two.
*/

/*!
    \page android-examples.html
    \title Android examples
    \brief Building the Qt 6 project in android/ for Android with Nt.

    \c{android/} is a Qt 6 project as a Qt project writes it, with \c{qt_add_executable()}. It builds for the
    desktop with Qt 6 or Nt, and for Android with Nt, into one APK per program, with the NDK:

    \badcode
    cmake -S android -B build-android -G Ninja \
      -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-26 \
      -DCMAKE_PREFIX_PATH=<prefix of Nt for Android> -DNT_HOST_TOOLS_DIR=<directory with ntmoc and ntrcc>
    cmake --build build-android
    adb install build-android/qt_hello.apk
    \endcode

    See \l{https://open-nt.github.io/Nt6/nt-android.html}{Nt on Android} for building Nt itself for Android.
*/

/*!
    \page zephyr-examples.html
    \title Zephyr examples
    \brief Building the Zephyr applications in zephyr/ with west.

    Each directory under \c{zephyr/} is a Zephyr application that uses Nt as a Zephyr module, with Nt Core,
    Nt Network and the modules each one names. This repository is not a west workspace, so Nt is passed with
    \c{-DNT_ROOT}, here a checkout of Nt next to it:

    \badcode
    west build -b mimxrt1170_evk/mimxrt1176/cm7 zephyr/hello -- -DNT_ROOT=$PWD/../Nt6
    west flash
    \endcode

    \c{zephyr/qemu} needs no board: it runs on an emulated one and prints PASS when Nt works there:

    \badcode
    west build -b mps2/an385 zephyr/qemu -t run -- -DNT_ROOT=$PWD/../Nt6
    \endcode

    \c{zephyr/tsn} checks Nt Tsn the same way: the clock of the network's time, a cycle timer, UDP with
    priorities and launch times, and what the Ethernet driver offloads. On the MIMXRT1170-EVKB its board file
    turns gPTP on, so the clock is the ENET controller's PTP clock:

    \badcode
    west build -b mps2/an385 zephyr/tsn -t run -- -DNT_ROOT=$PWD/../Nt6
    \endcode

    \section1 Example hardware

    \image Zephyr_IMX_RT1170.jpeg The weather station on an NXP i.MX RT1170 developer kit with a touch display

    This is an embedded target: the NXP i.MX RT1170 developer kit (MIMXRT1170-EVKB) with the RK055HDMIPI4MA0 touch
    display, running \c{zephyr/weather} on Zephyr. The program shows a live forecast, fetched over Ethernet with
    Nt Network, in a QML interface on Nt Quick Ultralite:

    \badcode
    west build -b mimxrt1170_evk@B/mimxrt1176/cm7 --shield rk055hdmipi4ma0 zephyr/weather -- \
        -DNT_ROOT=$PWD/../Nt6 -DNT_QMLTOCPP=$PWD/../Nt6/build/ntqmltocpp
    west flash -r linkserver
    \endcode

    The same interface also runs in a window on Linux; see \l{Zephyr: Weather Station}.

    \section1 More about Zephyr

    See \l{https://open-nt.github.io/Nt6/nt-zephyr.html}{Nt on Zephyr} for what Nt offers on Zephyr.
*/
