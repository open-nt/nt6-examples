// MIT License - see LICENSE
//
// The web platform of Kellings: the sound effects are played by the Web Audio code of shell.html and the medals are
// kept in localStorage. Everything else (the window, drawing, mouse, touch and keys) is Nt's wasm platform.
#include "../desktop/platform.h"

#include <emscripten.h>

// EM_JS puts each body on one line, at global scope: no // comments inside them.
// clang-format off
EM_JS_DEPS(kellings, "$stringToUTF8,$UTF8ToString");

EM_JS(void, js_sound, (int id), {
    if (window.KellingsSound) window.KellingsSound.play(id);
});

EM_JS(void, js_load, (char *buf, int len), {
    let s = '';
    try { s = localStorage.getItem('kellings-medals') || ''; } catch (e) {}
    stringToUTF8(s, buf, len);
});

EM_JS(void, js_save, (const char *s), {
    try { localStorage.setItem('kellings-medals', UTF8ToString(s)); } catch (e) {}
});

EM_JS(void, js_sound_label, (int on), {
    const b = document.querySelector('[data-key=m]');
    if (b) b.textContent = on ? 'Sound: on' : 'Sound: off';
});
// clang-format on

namespace kellings {

void platformInit(bool) {}

void platformPlay(kl::Sfx effect) { js_sound(int(effect)); }

std::string platformLoad() {
    char buf[256] = {};
    js_load(buf, int(sizeof buf));
    return std::string(buf);
}

void platformSave(const std::string &medals) { js_save(medals.c_str()); }

void platformSoundChanged(bool on) { js_sound_label(on ? 1 : 0); }

} // namespace kellings
