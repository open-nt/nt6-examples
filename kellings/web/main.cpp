// MIT License - see LICENSE
//
// Kellings in the browser: the same game core, compiled to WebAssembly with Emscripten. Nt has no WebAssembly
// platform yet, so this front end talks to the page directly: it copies the game's screen into the <canvas id="game">
// of shell.html, turns mouse, touch and key events into game input, plays the sound effects with the Web Audio code
// of shell.html and keeps the medals in localStorage.
#include "../core/game.h"

#include <emscripten.h>
#include <emscripten/html5.h>

#include <algorithm>
#include <cstring>
#include <string>

namespace {

kl::Game *game = nullptr;
double last = 0, acc = 0;

// The JavaScript below is stringified by EM_JS onto one line: no // comments inside it.
// js_present turns the 0xAARRGGBB pixels into the canvas's RGBA bytes.
// clang-format off
EM_JS(void, js_present, (const uint32_t *px, int w, int h), {
    if (!Module.kCtx) {
        const canvas = document.getElementById('game');
        Module.kCtx = canvas.getContext('2d');
        Module.kImg = Module.kCtx.createImageData(w, h);
        Module.kDst = new Uint32Array(Module.kImg.data.buffer);
    }
    const src = HEAPU32.subarray(px >> 2, (px >> 2) + w * h), dst = Module.kDst;
    for (let i = 0; i < w * h; i++) {
        const p = src[i];
        dst[i] = 0xFF000000 | ((p & 0xFF) << 16) | (p & 0xFF00) | ((p >>> 16) & 0xFF);
    }
    Module.kCtx.putImageData(Module.kImg, 0, 0);
});

EM_JS(void, js_sound, (int id), {
    if (window.KellingsSound) window.KellingsSound.play(id);
});

EM_JS(int, js_load, (char *buf, int len), {
    let s = '';
    try { s = localStorage.getItem('kellings-medals') || ''; } catch (e) {}
    stringToUTF8(s, buf, len);
    return s.length;
});

EM_JS(void, js_save, (const char *s), {
    try { localStorage.setItem('kellings-medals', UTF8ToString(s)); } catch (e) {}
});

EM_JS(void, js_sound_label, (int on), {
    const b = document.querySelector('[data-act=sound]');
    if (b) b.textContent = on ? 'Sound: on' : 'Sound: off';
});
// clang-format on

void toGame(double tx, double ty, double &x, double &y) {
    double w = 1, h = 1;
    emscripten_get_element_css_size("#game", &w, &h);
    x = tx * kl::Game::SW / w;
    y = ty * kl::Game::SH / h;
}

EM_BOOL onMouse(int type, const EmscriptenMouseEvent *e, void *) {
    double x, y;
    toGame(e->targetX, e->targetY, x, y);
    switch (type) {
    case EMSCRIPTEN_EVENT_MOUSEDOWN: game->pointerDown(x, y, false); break;
    case EMSCRIPTEN_EVENT_MOUSEMOVE: game->pointerMove(x, y, false); break;
    case EMSCRIPTEN_EVENT_MOUSEUP: game->pointerUp(x, y); break;
    case EMSCRIPTEN_EVENT_MOUSELEAVE: game->pointerLeave(); break;
    }
    return EM_TRUE;
}

EM_BOOL onTouch(int type, const EmscriptenTouchEvent *e, void *) {
    if (e->numTouches < 1) return EM_TRUE;
    const EmscriptenTouchPoint &t = e->touches[0];
    double x, y;
    toGame(t.targetX, t.targetY, x, y);
    switch (type) {
    case EMSCRIPTEN_EVENT_TOUCHSTART: game->pointerDown(x, y, true); break;
    case EMSCRIPTEN_EVENT_TOUCHMOVE: game->pointerMove(x, y, true); break;
    case EMSCRIPTEN_EVENT_TOUCHEND:
    case EMSCRIPTEN_EVENT_TOUCHCANCEL: game->pointerUp(x, y); game->pointerLeave(); break;
    }
    return EM_TRUE; // no mouse events, scrolling or zooming of the page as well
}

bool mapKey(const char *code, kl::Key &k) {
    using kl::Key;
    static const struct { const char *code; Key key; } table[] = {
        {"ArrowLeft", Key::Left}, {"ArrowRight", Key::Right}, {"ArrowUp", Key::Up}, {"ArrowDown", Key::Down},
        {"Enter", Key::Enter}, {"NumpadEnter", Key::Enter}, {"Space", Key::Space}, {"Escape", Key::Escape},
        {"KeyP", Key::P}, {"KeyF", Key::F}, {"KeyR", Key::R}, {"KeyM", Key::M}, {"KeyA", Key::A}, {"KeyD", Key::D},
        {"Equal", Key::Plus}, {"NumpadAdd", Key::Plus}, {"Minus", Key::Minus}, {"NumpadSubtract", Key::Minus},
        {"Digit1", Key::N1}, {"Digit2", Key::N2}, {"Digit3", Key::N3}, {"Digit4", Key::N4},
        {"Digit5", Key::N5}, {"Digit6", Key::N6}, {"Digit7", Key::N7}, {"Digit8", Key::N8}};
    for (const auto &e : table)
        if (std::strcmp(code, e.code) == 0) { k = e.key; return true; }
    return false;
}

EM_BOOL onKey(int type, const EmscriptenKeyboardEvent *e, void *) {
    kl::Key k;
    if (!mapKey(e->code, k)) return EM_FALSE;
    if (type == EMSCRIPTEN_EVENT_KEYDOWN) {
        if (!e->repeat) game->keyDown(k);
        if (k == kl::Key::M) js_sound_label(game->soundOn());
    } else game->keyUp(k);
    return EM_TRUE;
}

void frame() {
    const double now = emscripten_get_now();
    acc += std::min(250.0, now - last);
    last = now;
    while (acc >= kl::Game::TickMs) {
        game->tick();
        acc -= kl::Game::TickMs;
    }
    game->render();
    js_present(game->screen.px.data(), game->screen.w, game->screen.h);
}

} // namespace

// The buttons under the game in shell.html.
extern "C" EMSCRIPTEN_KEEPALIVE void kellings_button(int which) {
    switch (which) {
    case 0: game->togglePause(); break;
    case 1: game->toggleFast(); break;
    case 2: game->restartLevel(); break;
    case 3: game->toLevels(); break;
    case 4: game->setSoundOn(!game->soundOn()); js_sound_label(game->soundOn()); break;
    }
}

int main() {
    game = new kl::Game;
    game->sound = [](kl::Sfx s) { js_sound(int(s)); };
    game->loadProgress = [] {
        char buf[256] = {};
        js_load(buf, sizeof buf);
        return std::string(buf);
    };
    game->saveProgress = [](const std::string &s) { js_save(s.c_str()); };
    game->start();
    emscripten_set_mousedown_callback("#game", nullptr, EM_TRUE, onMouse);
    emscripten_set_mousemove_callback("#game", nullptr, EM_TRUE, onMouse);
    emscripten_set_mouseup_callback("#game", nullptr, EM_TRUE, onMouse);
    emscripten_set_mouseleave_callback("#game", nullptr, EM_TRUE, onMouse);
    emscripten_set_touchstart_callback("#game", nullptr, EM_TRUE, onTouch);
    emscripten_set_touchmove_callback("#game", nullptr, EM_TRUE, onTouch);
    emscripten_set_touchend_callback("#game", nullptr, EM_TRUE, onTouch);
    emscripten_set_touchcancel_callback("#game", nullptr, EM_TRUE, onTouch);
    emscripten_set_keydown_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, nullptr, EM_TRUE, onKey);
    emscripten_set_keyup_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, nullptr, EM_TRUE, onKey);
    last = emscripten_get_now();
    emscripten_set_main_loop(frame, 0, false);
    return 0;
}
