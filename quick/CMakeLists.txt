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

# The pictures of the guide, one for each document in scenes/: render_quick <Nt>/doc/images.
add_executable(render_quick render_quick.cpp)
target_compile_definitions(render_quick PRIVATE SCENES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/scenes")
target_link_libraries(render_quick PRIVATE Nt6::Quick Nt6::Widgets)
