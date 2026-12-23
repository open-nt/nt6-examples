# QML user interfaces with Nt Quick; see "Using Nt Quick" in the documentation. Every program takes `--grab <file>`,
# which writes a picture of its window and ends; the tests use it.
nt_add_resources(quick_resources quick.qrc)
foreach(_name gallery graphs effects)
    add_executable(quick_${_name} ${_name}.cpp show.h ${quick_resources})
    target_link_libraries(quick_${_name} PRIVATE Nt6::Quick)
    add_test(NAME quick_${_name} COMMAND quick_${_name} --grab ${CMAKE_CURRENT_BINARY_DIR}/quick_${_name}.png)
    set_tests_properties(quick_${_name} PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endforeach()

# A camera viewfinder with the QtMultimedia QML module, which an Nt with Nt Multimedia Quick has; it comes with
# Nt Multimedia and Nt Quick.
if(TARGET Nt6::Multimedia AND TARGET Nt6::MultimediaQuick)
    add_executable(quick_camera camera.cpp show.h ${quick_resources})
    target_link_libraries(quick_camera PRIVATE Nt6::Multimedia Nt6::Quick)
    add_test(NAME quick_camera COMMAND quick_camera --grab ${CMAKE_CURRENT_BINARY_DIR}/quick_camera.png)
    set_tests_properties(quick_camera PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
else()
    message(STATUS "The installed Nt has no Nt6::MultimediaQuick: quick_camera is left out")
endif()

# A mission log edited as rich text in a TextEdit and formatted from C++ with QTextCursor; TextEdit and
# QQuickTextDocument came after Nt 6.4.
get_target_property(_quick_includes Nt6::Quick INTERFACE_INCLUDE_DIRECTORIES)
set(_has_textedit OFF)
foreach(_dir ${_quick_includes})
    string(REGEX REPLACE "^\\$<BUILD_INTERFACE:(.*)>$" "\\1" _dir "${_dir}")
    if(EXISTS "${_dir}/qquicktextdocument.h" OR EXISTS "${_dir}/QtQuick/qquicktextdocument.h")
        set(_has_textedit ON)
    endif()
endforeach()
if(_has_textedit)
    add_executable(quick_richtext richtext.cpp show.h ${quick_resources})
    target_link_libraries(quick_richtext PRIVATE Nt6::Quick)
    nt_enable_automoc(quick_richtext)
    add_test(NAME quick_richtext COMMAND quick_richtext --grab ${CMAKE_CURRENT_BINARY_DIR}/quick_richtext.png)
    set_tests_properties(quick_richtext PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
else()
    message(STATUS "The installed Nt has no TextEdit: quick_richtext is left out")
endif()

# The pictures of the guide, one for each document in scenes/: render_quick <Nt>/doc/images.
add_executable(render_quick render_quick.cpp)
target_compile_definitions(render_quick PRIVATE SCENES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/scenes")
target_link_libraries(render_quick PRIVATE Nt6::Quick Nt6::Widgets)
