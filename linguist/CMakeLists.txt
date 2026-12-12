# MIT License - see LICENSE
#
# A notes window translated into German and French with Nt Linguist, switching language while it runs. The TS files
# are kept with the sources; open them in ntlinguist to translate. See "Using Nt Linguist" in the documentation.
#
#   cmake -S linguist -B build-linguist -DCMAKE_PREFIX_PATH=/snap/open-nt6/current/usr
#   cmake --build build-linguist --target update_translations   # after changing the texts: runs ntlupdate
#   ntlinguist linguist/notes_de.ts linguist/notes_fr.ts        # translate
#   cmake --build build-linguist                                # runs ntlrelease and embeds the .qm files
#   build-linguist/notes --lang de
cmake_minimum_required(VERSION 3.19)
if(NOT PROJECT_NAME)
    project(NtLinguistExamples LANGUAGES CXX)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    list(APPEND CMAKE_PREFIX_PATH /snap/open-nt6/current/usr)
    find_package(Nt6 6 REQUIRED COMPONENTS LinguistTools)
    enable_testing()
endif()

add_executable(notes notes.cpp notewindow.cpp notewindow.h preferences.ui)
target_link_libraries(notes PRIVATE Nt6::Widgets)
nt_enable_automoc(notes)
nt_enable_autouic(notes)

# ntlupdate reads the sources of notes, the form included, into the TS files (target update_translations); the build
# compiles them with ntlrelease and embeds the .qm files under :/i18n. notes_en.ts holds only the English plural
# forms ("1 note", "2 notes").
qt_add_translations(notes
    TS_FILES notes_de.ts notes_fr.ts
    PLURALS_TS_FILE notes_en.ts)

add_test(NAME notes COMMAND notes --check)
set_tests_properties(notes PROPERTIES ENVIRONMENT QT_QPA_PLATFORM=offscreen)
