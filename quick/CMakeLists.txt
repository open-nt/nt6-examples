# QML user interfaces with Nt Quick; see "Using Nt Quick" in the documentation. Every program takes `--grab <file>`,
# which writes a picture of its window and ends; the tests use it.
nt_add_resources(quick_resources quick.qrc)
foreach(_name gallery graphs effects)
    add_executable(quick_${_name} ${_name}.cpp show.h ${quick_resources})
    target_link_libraries(quick_${_name} PRIVATE Nt6::Quick)
    add_test(NAME quick_${_name} COMMAND quick_${_name} --grab ${CMAKE_CURRENT_BINARY_DIR}/quick_${_name}.png)
    set_tests_properties(quick_${_name} PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endforeach()

# The pictures of the guide, one for each document in scenes/: render_quick <Nt>/doc/images.
add_executable(render_quick render_quick.cpp)
target_compile_definitions(render_quick PRIVATE SCENES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/scenes")
target_link_libraries(render_quick PRIVATE Nt6::Quick Nt6::Widgets)
