# MIT License - see LICENSE
#
# weather_interface(<target>) adds the interface and the reading of forecasts, which the board and the host share.

function(weather_interface target)
    set(_dir ${CMAKE_CURRENT_FUNCTION_LIST_DIR})
    target_sources(${target} PRIVATE ${_dir}/src/weather.cpp ${_dir}/src/forecast.cpp)
    target_include_directories(${target} PRIVATE ${_dir}/src)
    # QML names the weather icons by their first part, so they are listed here.
    file(GLOB _icons RELATIVE ${_dir}/icons CONFIGURE_DEPENDS ${_dir}/icons/*.png)
    set(_fonts)
    if(NT_ROOT)
        set(_fonts FONT_FILES ${NT_ROOT}/third_party/noto-sans/NotoSans-Regular.ttf
            ${NT_ROOT}/third_party/noto-sans/NotoSans-Bold.ttf)
    endif()
    qul_add_target(${target}
        QML_FILES ${_dir}/qml/WeatherScreen.qml ${_dir}/qml/ForecastPage.qml ${_dir}/qml/PlacePage.qml
            ${_dir}/qml/Stat.qml ${_dir}/qml/Key.qml
        INTERFACE_FILES ${_dir}/src/report.h ${_dir}/src/weather.h
        IMPORT_PATHS ${_dir}/icons
        IMAGE_FILES ${_icons}
        ${_fonts})
endfunction()
