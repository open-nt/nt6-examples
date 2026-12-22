# MIT License - see LICENSE
#
# Maps and positions in QML with Nt Location and Nt Positioning; see "Using Nt Location". The program takes
# `--grab <file>`, which writes a picture of its window and ends; the test uses it.
nt_add_resources(location_resources location.qrc)
add_executable(vehicle_map vehicle_map.cpp ${location_resources})
# Nt Location and Nt Quick bring the QtLocation and QtPositioning QML modules, as Qt's do.
target_link_libraries(vehicle_map PRIVATE Nt6::Location Nt6::Positioning Nt6::Quick)
add_test(NAME vehicle_map COMMAND vehicle_map --grab ${CMAKE_CURRENT_BINARY_DIR}/vehicle_map.png)
set_tests_properties(vehicle_map PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
