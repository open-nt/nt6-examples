// MIT License - see LICENSE
/*!
    \page kellings-example.html
    \title Kellings
    \brief A puzzle game after Lemmings, on the desktop and in the browser, with one Nt front end.

    \l{https://open-nt.github.io/nt6-examples/kellings/}{Play Kellings in your browser.}

    \image kellings.png Kellings, the title screen and a level

    A mob of Kellys walks straight ahead until you hand out skills: Croc Grip, Brolly Glide, Bubbly Pop, Oi! Stop,
    Crate Stacker, Bat Basher, Opal Miner and Fossicker. Twelve scrolling levels across the outback and Brisbane are
    all pixel terrain, to be dug, bashed, mined and built on. Save enough Kellys to win a level.

    \section1 How it is built

    The game is a small C++ core with no Nt in it (\c{kellings/core/}): it draws everything into a 320x230 buffer
    and takes pointer and key events. This file is the front end: a QRasterWindow shows that buffer scaled up and
    passes on mouse and key events, and a QTimer runs the game at 12.5 ticks a second. The same front end runs on
    the desktop and, through the \c{wasm} platform of Nt GUI, in the browser, where the canvas of the page is the
    screen. Only the sound and the medals are per platform (\c{platform.h}): Nt FM and QSettings on the desktop,
    Web Audio and \c{localStorage} on the web.

    \section1 Building and running

    On the desktop, against an installed Nt:

    \badcode
    cmake -S kellings -B build-kellings && cmake --build build-kellings
    build-kellings/kellings                   play
    build-kellings/kellings --level 4         start at level 4
    build-kellings/kellings --no-sound
    \endcode

    For the browser, with Emscripten, against the source of Nt:

    \badcode
    emcmake cmake -S kellings -B build-web -DKELLINGS_NT_SOURCE=$PWD/../Nt6 && cmake --build build-web
    python3 -m http.server -d build-web       then open http://localhost:8000/
    \endcode

    Pick a skill on the toolbar, then click a Kelly. Scroll with the arrow keys, by pushing against the screen edge,
    by dragging or with the mini-map. Keys: 1-8 skills, P pause, F fast, +/- pour rate, R restart, Esc back, M
    sound, F11 or Alt+Enter full screen (desktop).

    \section1 Classes used

    QCommandLineParser, QGuiApplication, QImage, QKeyEvent, QMouseEvent, QPainter, QRasterWindow, QSettings, QTimer.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/kellings}{kellings/}
*/
#include "../core/game.h"
#include "platform.h"

#include <QtCore>
#include <QCursor>
#include <QGuiApplication>
#include <QImage>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QRasterWindow>

#include <cstdio>
#include <cstdlib>
#include <memory>
#include <optional>
#include <string_view>

namespace {

using kl::Game;
using kl::Key;
using kl::Sfx;

QImage frameImage(const kl::Canvas &c) {
    return QImage(reinterpret_cast<const uchar *>(c.px.data()), c.w, c.h, qsizetype(c.w) * 4, QImage::Format_ARGB32).copy();
}

std::optional<Key> mapKey(int key) {
    switch (key) {
    case Qt::Key_Left: return Key::Left;
    case Qt::Key_Right: return Key::Right;
    case Qt::Key_Up: return Key::Up;
    case Qt::Key_Down: return Key::Down;
    case Qt::Key_Return: case Qt::Key_Enter: return Key::Enter;
    case Qt::Key_Space: return Key::Space;
    case Qt::Key_Escape: return Key::Escape;
    case Qt::Key_P: return Key::P;
    case Qt::Key_F: return Key::F;
    case Qt::Key_R: return Key::R;
    case Qt::Key_M: return Key::M;
    case Qt::Key_A: return Key::A;
    case Qt::Key_D: return Key::D;
    case Qt::Key_Plus: case Qt::Key_Equal: return Key::Plus;
    case Qt::Key_Minus: case Qt::Key_Underscore: return Key::Minus;
    default:
        if (key >= Qt::Key_1 && key <= Qt::Key_8) return Key(int(Key::N1) + key - Qt::Key_1);
        return std::nullopt;
    }
}

class Window : public QRasterWindow {
public:
    explicit Window(Game &game) : m_game(game) {
        setTitle("Kellings");
        resize(Game::SW * 3, Game::SH * 3);
#ifdef __EMSCRIPTEN__
        setCursor(Qt::BlankCursor); // the game draws its own pointer
#endif
        m_game.sound = [](Sfx s) { kellings::platformPlay(s); };
        QObject::connect(&m_timer, &QTimer::timeout, this, [this] {
            m_game.tick();
            update();
        });
        m_timer.start(Game::TickMs);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        m_game.render();
        QPainter p(this);
        p.fillRect(QRect(0, 0, width(), height()), QColor(18, 10, 8));
        const QRect r = target();
        p.drawImage(r, frameImage(m_game.screen));
    }

    void mousePressEvent(QMouseEvent *e) override {
        const QPointF q = toGame(e->position());
        m_game.pointerDown(q.x(), q.y(), false);
        update();
    }
    void mouseMoveEvent(QMouseEvent *e) override {
        const QPointF q = toGame(e->position());
        m_game.pointerMove(q.x(), q.y(), false);
    }
    void mouseReleaseEvent(QMouseEvent *e) override {
        const QPointF q = toGame(e->position());
        m_game.pointerUp(q.x(), q.y());
        update();
    }
    void keyPressEvent(QKeyEvent *e) override {
        if (e->key() == Qt::Key_F11 || ((e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) && (e->modifiers() & Qt::AltModifier))) {
            windowState() == Qt::WindowFullScreen ? showNormal() : showFullScreen();
            return;
        }
        if (e->isAutoRepeat()) return;
        if (auto k = mapKey(e->key())) {
            m_game.keyDown(*k);
            if (*k == Key::M) kellings::platformSoundChanged(m_game.soundOn());
        }
        update();
    }
    void keyReleaseEvent(QKeyEvent *e) override {
        if (e->isAutoRepeat()) return;
        if (auto k = mapKey(e->key())) m_game.keyUp(*k);
    }
    bool event(QEvent *e) override {
        if (e->type() == QEvent::Leave) m_game.pointerLeave();
        return QRasterWindow::event(e);
    }

private:
    // The largest whole-pixel scale that fits, centred; a window smaller than the game shrinks it. On the web the
    // page gives the canvas the game's shape, and the game fills it.
    QRect target() const {
#ifdef __EMSCRIPTEN__
        const double f = std::min(double(width()) / Game::SW, double(height()) / Game::SH);
        const int fw = int(Game::SW * f), fh = int(Game::SH * f);
        return QRect((width() - fw) / 2, (height() - fh) / 2, fw, fh);
#else
        const int s = std::max(1, std::min(width() / Game::SW, height() / Game::SH));
        const int w = Game::SW * s, h = Game::SH * s;
        return QRect((width() - w) / 2, (height() - h) / 2, w, h);
#endif
    }
    QPointF toGame(const QPointF &pos) const {
        const QRect r = target();
        return QPointF((pos.x() - r.x()) * Game::SW / r.width(), (pos.y() - r.y()) * Game::SH / r.height());
    }

    Game &m_game;
    QTimer m_timer;
};

} // namespace

int main(int argc, char **argv) {
    for (int i = 1; i < argc; ++i)
        if (std::string_view(argv[i]) == "--shot") ::setenv("QT_QPA_PLATFORM", "offscreen", 0);
    QGuiApplication app(argc, argv);
    QCommandLineParser parser;
    parser.setApplicationDescription("Kellings: save all the Kellys.");
    parser.addHelpOption();
    const QCommandLineOption levelOpt("level", "Start at this level, 1 to 12.", "n");
    const QCommandLineOption silentOpt("no-sound", "Play without sound.");
    const QCommandLineOption shotOpt("shot", "Play a level offscreen with its demo solution, save a frame and quit.", "file");
    const QCommandLineOption framesOpt("frames", "Ticks to run before --shot.", "n", "300");
    parser.addOptions({levelOpt, silentOpt, shotOpt, framesOpt});
    parser.process(app);
    const int level = parser.isSet(levelOpt) ? std::clamp(parser.value(levelOpt).toInt(), 1, 12) - 1 : -1;

    if (parser.isSet(shotOpt)) {
        auto def = std::make_shared<kl::LevelDef>(*kl::levelDef(std::max(0, level)));
        def->vw = Game::SW;
        kl::World world(def);
        kl::Canvas frame(Game::SW, Game::PF);
        for (int i = 0, n = parser.value(framesOpt).toInt(); i < n; ++i) world.step();
        world.draw(frame);
        if (!frameImage(frame).scaled(Game::SW * 3, Game::PF * 3).save(parser.value(shotOpt))) {
            std::fprintf(stderr, "kellings: cannot write %s\n", qPrintable(parser.value(shotOpt)));
            return 1;
        }
        return 0;
    }

    kellings::platformInit(!parser.isSet(silentOpt));
    Game game;
    game.loadProgress = [] { return kellings::platformLoad(); };
    game.saveProgress = [](const std::string &s) { kellings::platformSave(s); };
    game.start();
    if (level >= 0) game.playLevel(level);
    Window window(game);
#ifdef __EMSCRIPTEN__
    window.showMaximized(); // the whole canvas of the page, following its size
#else
    window.show();
#endif
    return app.exec();
}
