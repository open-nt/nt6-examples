# MIT License - see LICENSE
#
# All the Nt examples, built against an installed Nt such as the snap:
#
#   cmake -S . -B build -DCMAKE_PREFIX_PATH=/snap/open-nt6/current/usr
#   cmake --build build
#   ctest --test-dir build
#
# hello/, signals/, widgets/, designer/ and linguist/ are also projects of their own: `cmake -S hello -B build-hello`.
# qt/ builds the widget examples against Qt 6 instead and is not part of this project; zephyr/ holds Zephyr
# applications built with west (see zephyr/hello/CMakeLists.txt). Programs that need a module the installed Nt
# was built without (Vulkan, Multimedia, ...) are left out with a message.
cmake_minimum_required(VERSION 3.18)
project(Nt6Examples LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# The snap's default location, so that a plain `cmake -S . -B build` finds it too.
list(APPEND CMAKE_PREFIX_PATH /snap/open-nt6/current/usr)
find_package(Nt6 6 REQUIRED)

enable_testing()

# The smallest program: a QCoreApplication and a timer.
add_subdirectory(hello)

# A text chat on the local network with Nt Comms; it also builds for Android with the NDK (see comms/CMakeLists.txt).
if(TARGET Nt6::Comms)
    add_subdirectory(comms)
else()
    message(STATUS "Nt Comms is not in the installed Nt: leaving out comms/")
endif()

# The patterns of the "Signals and Slots" guide; it checks itself.
add_subdirectory(signals)
add_test(NAME signals COMMAND signals)

# A form, a tour of the widgets and a program that renders each widget to a picture.
add_subdirectory(widgets)

# A form drawn in ntdesigner, compiled in with ntuic and loaded at run time with QUiLoader.
if(TARGET Nt6::UiTools AND COMMAND nt_enable_autouic)
    add_subdirectory(designer)
else()
    message(STATUS "Nt UiTools or ntuic is not in the installed Nt: leaving out designer/")
endif()

# A notes window translated into German and French with Nt Linguist (ntlupdate, ntlrelease, ntlinguist).
if(Nt6_LinguistTools_FOUND)
    add_subdirectory(linguist)
else()
    message(STATUS "Nt Linguist is not in the installed Nt: leaving out linguist/")
endif()

# Same flow as a Qt project using CMAKE_AUTOMOC.
add_executable(moc_example moc/main.cpp moc/shape.h)
target_link_libraries(moc_example PRIVATE Nt6::Core)
nt_enable_automoc(moc_example)

# A test written the way a Qt project writes one, with the .moc file included.
add_executable(tst_counter test/tst_counter.cpp)
target_link_libraries(tst_counter PRIVATE Nt6::Test)
nt_enable_automoc(tst_counter)
add_test(NAME tst_counter COMMAND tst_counter)

# A window that is painted with QPainter; see "Using Nt GUI" in the documentation.
add_executable(hello_window gui/hello_window.cpp)
target_link_libraries(hello_window PRIVATE Nt6::Gui)

# A QPainter benchmark (ruler, circles, bezier graphs, bars, icons & text) that prints frame rates; the raster
# and the OpenGL paint engine can be switched between at run time.
add_executable(painter_bench gui/painter_bench.cpp)
target_link_libraries(painter_bench PRIVATE Nt6::Gui Nt6::OpenGL)

# Paths, gradients, pens and transformations, antialiased, in software or with OpenGL (painting --gl); it also renders
# the pictures of the "Painting" guide of Nt (painting --write <Nt>/doc/images) and times the scenes (painting --bench).
add_executable(painting gui/painting.cpp)
target_link_libraries(painting PRIVATE Nt6::OpenGL)

# An OpenGL window painted with OpenGL and QPainter, with or without vsync; see QOpenGLWindow.
add_executable(glwindow opengl/glwindow.cpp)
target_link_libraries(glwindow PRIVATE Nt6::OpenGL)

# The pixel art of the platform game, drawn on one sheet for review.
add_executable(sprite_sheet platformer/sprite_sheet.cpp platformer/sprites.h)
target_link_libraries(sprite_sheet PRIVATE Nt6::Gui)

# A platform game: Nt Gamepad for the controls, Nt FM for the sound effects and for the MIDI soundtrack.
add_executable(mochimaru platformer/mochimaru.cpp platformer/sprites.h)
target_link_libraries(mochimaru PRIVATE Nt6::Gui Nt6::OpenGL Nt6::Gamepad Nt6::FM xcb)

# Kellings, a puzzle game after Lemmings: a C++ core shared by an Nt desktop front end (QRasterWindow, Nt FM) and a
# WebAssembly one for the browser (kellings/web, built with Emscripten; see kellings/README.md). kellings_solve plays
# every level with its demo solution.
if(TARGET Nt6::FM)
    add_subdirectory(kellings)
else()
    message(STATUS "No Nt6::FM: kellings is left out")
endif()

# A progressive path tracer on the Vulkan ray tracing pipeline, with NVIDIA shader execution reordering, ray tracing
# position fetch and procedural spheres; see "Using Nt Vulkan" in the documentation. The SPIR-V shaders are checked in
# (raytracing/shaders/compile.sh rebuilds them with glslc). Needs an Nt built with the Vulkan headers, and headers
# from Vulkan 1.3.250 or later for position fetch (Ubuntu 22.04's are older).
include(CheckCXXSourceCompiles)
check_cxx_source_compiles("
#include <vulkan/vulkan.h>
int main() {
    VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR f{};
    VkPhysicalDeviceRayTracingInvocationReorderFeaturesNV r{};
    return int(f.sType) + int(r.sType) + int(VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DATA_ACCESS_KHR);
}" NT_EXAMPLES_VULKAN_RT_HEADERS)
if(NT_EXAMPLES_VULKAN_RT_HEADERS)
    nt_add_resources(pathtracer_resources raytracing/shaders/pathtracer.qrc)
    add_executable(pathtracer raytracing/pathtracer.cpp ${pathtracer_resources})
    target_link_libraries(pathtracer PRIVATE Nt6::Gui)

    # DLSS Ray Reconstruction is an opt-in build against NVIDIA's DLSS SDK, which is proprietary and not part of this
    # repository: clone https://github.com/NVIDIA/DLSS (its licence applies) and pass -DDLSS_SDK=<that checkout>. The path
    # tracer then offers --dlss and the N key on RTX GPUs; the feature library is loaded from the SDK's lib/Linux_x86_64/rel.
    set(DLSS_SDK "" CACHE PATH "A checkout of NVIDIA's DLSS SDK, to build the path tracer with DLSS Ray Reconstruction")
    if(DLSS_SDK AND EXISTS "${DLSS_SDK}/include/nvsdk_ngx_helpers_dlssd_vk.h" AND EXISTS "${DLSS_SDK}/lib/Linux_x86_64/libnvsdk_ngx.a")
        target_compile_definitions(pathtracer PRIVATE HAVE_DLSS DLSS_SDK_LIB_DIR="${DLSS_SDK}/lib/Linux_x86_64/rel")
        target_include_directories(pathtracer SYSTEM PRIVATE "${DLSS_SDK}/include")
        target_link_libraries(pathtracer PRIVATE "${DLSS_SDK}/lib/Linux_x86_64/libnvsdk_ngx.a" ${CMAKE_DL_LIBS})
        message(STATUS "pathtracer: DLSS Ray Reconstruction from ${DLSS_SDK}")
    elseif(DLSS_SDK)
        message(WARNING "DLSS_SDK=${DLSS_SDK} lacks include/nvsdk_ngx_helpers_dlssd_vk.h or lib/Linux_x86_64/libnvsdk_ngx.a")
    endif()
else()
    message(STATUS "The Vulkan headers lack ray tracing position fetch: leaving out pathtracer")
endif()

# Shows an SVG file in a window, or converts what it draws; see "Using Nt SVG" in the documentation.
add_executable(svg_viewer svg/svg_viewer.cpp)
target_link_libraries(svg_viewer PRIVATE Nt6::SvgWidgets)

# Prints a report through the print dialog, the preview or to a PDF file; see "Using Nt Print Support".
if(TARGET Nt6::PrintSupport)
    add_executable(print_preview printsupport/print_preview.cpp)
    target_link_libraries(print_preview PRIVATE Nt6::PrintSupport)
    add_test(NAME print_preview COMMAND print_preview --pdf ${CMAKE_CURRENT_BINARY_DIR}/print_preview.pdf)
    set_tests_properties(print_preview PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
else()
    message(STATUS "Nt Print Support is not in the installed Nt: leaving out print_preview")
endif()

# A serial terminal; see "Using Nt Serial Port" in the documentation.
add_executable(serialterm serialport/serialterm.cpp)
target_link_libraries(serialterm PRIVATE Nt6::SerialPort)

# Lists the Bluetooth devices nearby and reads the battery level of a Low Energy device; see "Using Nt Bluetooth" in
# the documentation. Nt Bluetooth is built for Linux only, and the program needs BlueZ and an adapter to do anything.
if(TARGET Nt6::Bluetooth)
    add_executable(btscan bluetooth/btscan.cpp)
    target_link_libraries(btscan PRIVATE Nt6::Bluetooth)
else()
    message(STATUS "Nt Bluetooth is not in the installed Nt: leaving out bluetooth/")
endif()

# An echo server and client; see "Using Nt WebSockets" in the documentation.
add_executable(websocket_echo websockets/echo.cpp)
target_link_libraries(websocket_echo PRIVATE Nt6::WebSockets)

# A small web service; see "Using Nt HTTP Server" in the documentation.
add_executable(hello_server httpserver/hello_server.cpp)
target_link_libraries(hello_server PRIVATE Nt6::HttpServer)

# A gRPC client of the Greeter service, generated from grpc/proto/helloworld.proto; see "Using Nt GRPC" in the
# documentation.
if(TARGET Nt6::Grpc AND COMMAND qt_add_grpc)
    qt_add_protobuf(grpc_greeter_client
        PROTO_FILES grpc/proto/helloworld.proto
        PROTO_INCLUDES grpc/proto)
    qt_add_grpc(grpc_greeter_client CLIENT
        PROTO_FILES grpc/proto/helloworld.proto
        PROTO_INCLUDES grpc/proto)
    add_executable(grpc_greeter grpc/greeter.cpp)
    target_link_libraries(grpc_greeter PRIVATE grpc_greeter_client)
else()
    message(STATUS "Nt GRPC is not in the installed Nt: leaving out grpc/")
endif()

# A traffic light run by Nt State Machine, and the same light written in SCXML and read by Nt SCXML; both check
# themselves. See "Using Nt State Machine and Nt SCXML" in the documentation.
if(TARGET Nt6::StateMachine)
    add_executable(statemachine_trafficlight statemachine/trafficlight.cpp)
    target_link_libraries(statemachine_trafficlight PRIVATE Nt6::StateMachine)
    nt_enable_automoc(statemachine_trafficlight)
    add_test(NAME statemachine_trafficlight COMMAND statemachine_trafficlight)
else()
    message(STATUS "Nt State Machine is not in the installed Nt: leaving out statemachine/trafficlight.cpp")
endif()
if(TARGET Nt6::Scxml)
    add_executable(scxml_trafficlight statemachine/scxml_trafficlight.cpp)
    target_link_libraries(scxml_trafficlight PRIVATE Nt6::Scxml)
    target_compile_definitions(scxml_trafficlight PRIVATE
        TRAFFICLIGHT_SCXML="${CMAKE_CURRENT_SOURCE_DIR}/statemachine/trafficlight.scxml")
    add_test(NAME scxml_trafficlight COMMAND scxml_trafficlight)
else()
    message(STATUS "Nt SCXML is not in the installed Nt: leaving out statemachine/scxml_trafficlight.cpp")
endif()

# A thermostat shared with Nt Remote Objects: thermostat_server shares it, thermostat_client follows and sets it
# through a replica generated from remoteobjects/thermostat.rep, and remoteobjects_selftest runs both in one program
# and checks itself. See "Using Nt Remote Objects" in the documentation.
if(TARGET Nt6::RemoteObjects AND COMMAND qt_add_repc_replicas)
    add_executable(thermostat_server remoteobjects/server.cpp remoteobjects/thermostat.h)
    qt_add_repc_sources(thermostat_server remoteobjects/thermostat.rep)
    add_executable(thermostat_client remoteobjects/client.cpp)
    qt_add_repc_replicas(thermostat_client remoteobjects/thermostat.rep)
    add_executable(remoteobjects_selftest remoteobjects/selftest.cpp remoteobjects/thermostat.h)
    qt_add_repc_merged(remoteobjects_selftest remoteobjects/thermostat.rep)
    add_test(NAME remoteobjects_selftest COMMAND remoteobjects_selftest)
else()
    message(STATUS "Nt Remote Objects is not in the installed Nt: leaving out remoteobjects/")
endif()

# Vehicle telemetry over DTLS (QDtls, QDtlsClientVerifier) and the state of the network (QNetworkInformation); Nt
# releases after 6.3 have both. The self-test of the telemetry needs a certificate, which the openssl program makes.
include(CheckCXXSourceCompiles)
set(CMAKE_REQUIRED_LIBRARIES Nt6::Network)
check_cxx_source_compiles("#include <QtNetwork>
#ifdef QT_NO_DTLS
#error no DTLS
#endif
int main() { QDtls dtls(QSslSocket::SslClientMode); return dtls.mtuHint(); }" NT_EXAMPLES_HAVE_DTLS)
check_cxx_source_compiles("#include <QtNetwork>
#ifdef QT_NO_NETWORKINFORMATION
#error no QNetworkInformation
#endif
int main() { return QNetworkInformation::availableBackends().size(); }" NT_EXAMPLES_HAVE_NETWORKINFORMATION)
check_cxx_source_compiles("#include <QtNetwork>
int main() {
    QNetworkDiskCache cache;
    QHttpMultiPart form;
    QDnsLookup dns;
    return int(QNetworkCookie::parseCookies(\"a=1\").size()) + int(dns.type());
}" NT_EXAMPLES_HAVE_NETWORK_DEPTH)
unset(CMAKE_REQUIRED_LIBRARIES)
if(NT_EXAMPLES_HAVE_DTLS)
    add_executable(dtls_telemetry network/telemetry.cpp)
    target_link_libraries(dtls_telemetry PRIVATE Nt6::Network)
    find_program(OPENSSL_PROGRAM openssl)
    if(OPENSSL_PROGRAM)
        add_test(NAME dtls_telemetry_certificate
            COMMAND "${OPENSSL_PROGRAM}" req -x509 -newkey ec -pkeyopt ec_paramgen_curve:P-256 -nodes -days 2
                -subj /CN=localhost -addext subjectAltName=DNS:localhost,IP:127.0.0.1
                -keyout "${CMAKE_CURRENT_BINARY_DIR}/telemetry-base.key"
                -out "${CMAKE_CURRENT_BINARY_DIR}/telemetry-base.pem")
        set_tests_properties(dtls_telemetry_certificate PROPERTIES FIXTURES_SETUP telemetry_certificate)
        add_test(NAME dtls_telemetry_selftest
            COMMAND dtls_telemetry selftest --cert "${CMAKE_CURRENT_BINARY_DIR}/telemetry-base.pem"
                --key "${CMAKE_CURRENT_BINARY_DIR}/telemetry-base.key")
        set_tests_properties(dtls_telemetry_selftest PROPERTIES FIXTURES_REQUIRED telemetry_certificate)
    else()
        message(STATUS "No openssl program: dtls_telemetry is built, but its self-test is left out")
    endif()
else()
    message(STATUS "The installed Nt has no QDtls: leaving out network/telemetry.cpp")
endif()
if(NT_EXAMPLES_HAVE_NETWORKINFORMATION)
    add_executable(network_status network/networkstatus.cpp)
    target_link_libraries(network_status PRIVATE Nt6::Network)
    add_test(NAME network_status COMMAND network_status --once)
else()
    message(STATUS "The installed Nt has no QNetworkInformation: leaving out network/networkstatus.cpp")
endif()
# A web client with a disk cache, saved cookies, proxies and multipart uploads, and a DNS tool (Nt after 6.4).
if(NT_EXAMPLES_HAVE_NETWORK_DEPTH)
    add_executable(web_client network/webclient.cpp)
    target_link_libraries(web_client PRIVATE Nt6::Network)
    add_test(NAME web_client_selftest COMMAND web_client selftest)
else()
    message(STATUS "The installed Nt has no QNetworkDiskCache, QHttpMultiPart or QDnsLookup: leaving out network/webclient.cpp")
endif()

# A gateway from the CAN bus of a vehicle to Modbus TCP (QCanDbcFileParser, QCanFrameProcessor, QModbusTcpServer); Nt
# releases after 6.4 have them. Its self-test runs a simulated vehicle on a virtual CAN bus inside the process.
if(TARGET Nt6::SerialBus)
    set(CMAKE_REQUIRED_LIBRARIES Nt6::SerialBus)
    check_cxx_source_compiles("#include <QtSerialBus>
int main() { QModbusTcpServer server; QCanFrameProcessor processor; return server.serverAddress(); }"
        NT_EXAMPLES_HAVE_MODBUS)
    unset(CMAKE_REQUIRED_LIBRARIES)
endif()
if(NT_EXAMPLES_HAVE_MODBUS)
    add_executable(can_modbus_gateway serialbus/gateway.cpp)
    target_link_libraries(can_modbus_gateway PRIVATE Nt6::SerialBus Nt6::Network)
    add_test(NAME can_modbus_gateway COMMAND can_modbus_gateway --selftest)
else()
    message(STATUS "The installed Nt has no CAN frame processor or Modbus: leaving out serialbus/gateway.cpp")
endif()

# A clock on the session bus; see "Using Nt D-Bus" in the documentation.
add_executable(dbus_clock dbus/clock.cpp)
target_link_libraries(dbus_clock PRIVATE Nt6::DBus)
nt_enable_automoc(dbus_clock)

# A triangle rendered with hardware ray tracing in a QVulkanWindow; see "Using Nt Vulkan" in the documentation. The
# SPIR-V shaders are checked in (vulkan/shaders/compile.sh rebuilds them with glslc). Needs an Nt built with the Vulkan
# headers, like the path tracer.
nt_add_resources(rtriangle_resources vulkan/shaders/rtriangle.qrc)
add_executable(rtriangle vulkan/rtriangle.cpp ${rtriangle_resources})
target_link_libraries(rtriangle PRIVATE Nt6::Gui)

# A live dashboard of charts, and the program that renders the pictures of the "Using Nt Charts" guide
# (render_charts <Nt>/doc/images).
if(TARGET Nt6::Charts)
    add_executable(chart_dashboard charts/dashboard.cpp)
    target_link_libraries(chart_dashboard PRIVATE Nt6::Charts)
    add_executable(render_charts charts/render_charts.cpp)
    target_link_libraries(render_charts PRIVATE Nt6::Charts)
else()
    message(STATUS "No Nt6::Charts: chart_dashboard and render_charts are left out")
endif()

# Scripting with QJSEngine, and a QML document with a C++ type; see "Using Nt Qml" and "Using Nt QML".
if(TARGET Nt6::Qml)
    add_executable(js_scripting qml/scripting.cpp)
    target_link_libraries(js_scripting PRIVATE Nt6::Qml)
    nt_enable_automoc(js_scripting)
    add_executable(hello_qml qml/hello_qml.cpp)
    target_link_libraries(hello_qml PRIVATE Nt6::Qml)
    nt_enable_automoc(hello_qml)
else()
    message(STATUS "No Nt6::Qml: js_scripting and hello_qml are left out")
endif()

# A vehicle speed gauge and compass rose in QML, drawn with Qt Quick Shapes and Canvas; see "Using Nt Quick".
if(TARGET Nt6::Quick)
    add_executable(gauge quick/gauge.cpp)
    target_link_libraries(gauge PRIVATE Nt6::Quick)
else()
    message(STATUS "No Nt6::Quick: gauge is left out")
endif()

# A vehicle alarm list in QML: a ListView of a ListModel that C++ adds to, and a crew panel made of Qt Quick
# Controls (menus, a drawer, a swipe view, dials and sliders); see "Using Nt Quick".
if(TARGET Nt6::Quick)
    add_executable(alarm_list quick/alarm_list.cpp)
    target_link_libraries(alarm_list PRIVATE Nt6::Quick)
    add_executable(crew_panel quick/crew_panel.cpp)
    target_link_libraries(crew_panel PRIVATE Nt6::Quick)
else()
    message(STATUS "No Nt6::Quick: alarm_list and crew_panel are left out")
endif()

# Controls, live graphs, particles and effects in QML, and the program that renders the pictures of the "Using Nt Quick"
# guide. The graphs came with Nt 6.4.
if(TARGET Nt6::Quick AND TARGET Qt6::Graphs)
    add_subdirectory(quick)
else()
    message(STATUS "The installed Nt has no Nt6::Quick with QtGraphs: leaving out the programs of quick/CMakeLists.txt")
endif()

# A vehicle followed on a map in QML, from a recorded GNSS drive: PositionSource, SatelliteSource, MapView and the map
# items of Nt Positioning and Nt Location; see "Using Nt Location". It needs an Nt with their QML modules.
if(TARGET Nt6::LocationQuick AND TARGET Nt6::PositioningQuick)
    add_subdirectory(location)
else()
    message(STATUS "The installed Nt has no QtLocation QML module: leaving out location/")
endif()

# A 3D view of a vehicle with Nt Quick 3D: built-in meshes, lights, a camera turned by dragging, and picking; see
# "Using Nt Quick 3D".
if(TARGET Nt6::Quick3D)
    add_executable(vehicle_view quick3d/vehicle_view.cpp)
    target_link_libraries(vehicle_view PRIVATE Nt6::Quick3D)
else()
    message(STATUS "No Nt6::Quick3D: vehicle_view is left out")
endif()

# An address book in an SQLite database; see "Using Nt SQL" in the documentation.
if(TARGET Nt6::Sql)
    add_executable(contacts sql/contacts.cpp)
    target_link_libraries(contacts PRIVATE Nt6::Sql)
else()
    message(STATUS "No Nt6::Sql: contacts is left out")
endif()

# A push-to-talk switch on a GPIO line; see "Using Nt GPIO" in the documentation.
if(TARGET Nt6::Gpio)
    add_executable(ptt gpio/ptt.cpp)
    target_link_libraries(ptt PRIVATE Nt6::Gpio)
else()
    message(STATUS "No Nt6::Gpio: ptt is left out")
endif()

# An SSD1322 OLED and an HD44780 LCD; the source is the Zephyr application zephyr/displays, built here for the
# desktop to run against Nt's ntdisplayemu bench: `NT_GPIO_EMULATOR=ntdisplayemu ./nt_displays`.
if(TARGET Nt6::Gpio)
    get_target_property(_nt_gpio_includes Nt6::Gpio INTERFACE_INCLUDE_DIRECTORIES)
    set(_nt_have_displays OFF)
    foreach(_dir IN LISTS _nt_gpio_includes)
        if(EXISTS "${_dir}/qssd1322display.h" OR EXISTS "${_dir}/QtGpio/qssd1322display.h")
            set(_nt_have_displays ON)
        endif()
    endforeach()
    if(_nt_have_displays)
        add_executable(nt_displays zephyr/displays/src/main.cpp)
        target_link_libraries(nt_displays PRIVATE Nt6::Gpio)
    else()
        message(STATUS "The installed Nt GPIO has no QSsd1322Display: nt_displays is left out")
    endif()
endif()

# Prints what the gamepads do; see "Using Nt Gamepad" in the documentation.
if(TARGET Nt6::Gamepad)
    add_executable(gamepadinfo gamepad/gamepadinfo.cpp)
    target_link_libraries(gamepadinfo PRIVATE Nt6::Gamepad)
else()
    message(STATUS "No Nt6::Gamepad: gamepadinfo is left out")
endif()

# Prints what a glTF file holds; see "Using Nt glTF" in the documentation.
if(TARGET Nt6::Gltf)
    add_executable(gltfinfo gltf/gltfinfo.cpp)
    target_link_libraries(gltfinfo PRIVATE Nt6::Gltf)
else()
    message(STATUS "No Nt6::Gltf: gltfinfo is left out")
endif()

# Audio devices and a tone, WAV playback, decoding, recording, the camera and a viewfinder; see "Using Nt Multimedia".
if(TARGET Nt6::Multimedia)
    foreach(program audiodevices audioplayer camera recorder decoder)
        add_executable(${program} multimedia/${program}.cpp)
        target_link_libraries(${program} PRIVATE Nt6::Multimedia)
    endforeach()
    if(TARGET Nt6::MultimediaWidgets)
        add_executable(viewfinder multimedia/viewfinder.cpp)
        target_link_libraries(viewfinder PRIVATE Nt6::MultimediaWidgets)
    endif()
else()
    message(STATUS "No Nt6::Multimedia: the multimedia examples are left out")
endif()

# FM sound effects and chip music, from C++ and from a QML document; see "Using Nt FM" in the documentation.
if(TARGET Nt6::FM)
    add_executable(fmplay fm/fmplay.cpp)
    target_link_libraries(fmplay PRIVATE Nt6::FM)
    if(TARGET Nt6::FMQml)
        add_executable(fmqml fm/fmqml.cpp)
        target_link_libraries(fmqml PRIVATE Nt6::FMQml)
    endif()
else()
    message(STATUS "No Nt6::FM: fmplay and fmqml are left out")
endif()
