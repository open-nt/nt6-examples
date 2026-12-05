// MIT License - see LICENSE
//
// What the Nt front end (main.cpp) needs from the platform it runs on: the sound effects and a place for the medals.
// desktop/platform.cpp makes them with Nt FM and QSettings, web/platform.cpp with Web Audio and localStorage.
#pragma once

#include "../core/game.h"

#include <string>

namespace kellings {

void platformInit(bool sound);                 // after the QGuiApplication exists
void platformPlay(kl::Sfx effect);              // a sound effect
std::string platformLoad();                     // the medals, as saved
void platformSave(const std::string &medals);
void platformSoundChanged(bool on);             // the M key turned the sound on or off

} // namespace kellings
