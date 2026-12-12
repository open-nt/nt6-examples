# MIT License - see LICENSE
#
# A form drawn in ntdesigner, used in the two ways Qt offers: compiled in with ntuic, and loaded at run time with
# QUiLoader. Open contactdialog.ui in ntdesigner to change it; see "Using Nt Designer" in the documentation.
#
#   cmake -S designer -B build-designer -DCMAKE_PREFIX_PATH=/snap/open-nt6/current/usr
#   cmake --build build-designer
#   build-designer/designer_form
cmake_minimum_required(VERSION 3.18)
if(NOT PROJECT_NAME)
    project(NtDesignerExamples LANGUAGES CXX)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    list(APPEND CMAKE_PREFIX_PATH /snap/open-nt6/current/usr)
    find_package(Nt6 6 REQUIRED)
    enable_testing()
endif()

# Compiled in: contactdialog.h includes "ui_contactdialog.h", which AUTOUIC makes from contactdialog.ui with ntuic.
# (nt_wrap_ui(), or qt_wrap_ui(), does the same without AUTOUIC.) AUTOMOC handles the Q_OBJECT of ContactDialog.
add_executable(designer_form designer_form.cpp contactdialog.cpp contactdialog.h contactdialog.ui)
target_link_libraries(designer_form PRIVATE Nt6::Widgets)
nt_enable_automoc(designer_form)
nt_enable_autouic(designer_form)
add_test(NAME designer_form COMMAND designer_form --check)

# Loaded at run time: the form is put in the program's resources and read by QUiLoader.
qt_add_resources(designer_loader_resources designer.qrc)
add_executable(designer_loader designer_loader.cpp ${designer_loader_resources})
target_link_libraries(designer_loader PRIVATE Nt6::UiTools)
add_test(NAME designer_loader COMMAND designer_loader --check)
set_tests_properties(designer_form designer_loader PROPERTIES ENVIRONMENT QT_QPA_PLATFORM=offscreen)
