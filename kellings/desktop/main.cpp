// MIT License - see LICENSE
//
// Kellings for the desktop, with Nt: a QRasterWindow shows the game's 320x230 screen scaled up to whole pixels, a
// QTimer runs it at 12.5 ticks a second, Nt FM makes the sound effects and QSettings keeps the medals.
//
//   kellings                         play
//   kellings --level 4               start straight into level 4
//   kellings --no-sound              play without sound
//   kellings --shot out.png --level 1 --frames 400    run a level offscreen with its demo solution and save a frame
//
// Mouse: pick a skill on the toolbar, then click a Kelly; drag, push against the screen edge or click the mini-map
// to scroll. Keys: 1-8 skills, arrows scroll, P pause, F fast, +/- pour rate, R restart, Esc back, M sound,
// F11 or Alt+Enter full screen.
#include "../core/game.h"

#include <QtCore>
#include <QtFM>
#include <QtGui>

#include <array>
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

// The sound effects, made by the FM synthesizer of Nt FM from a category and a seed.
class Sound {
public:
    explicit Sound(bool enabled) {
        if (!enabled) return;
        m_engine = std::make_unique<QtFM::Engine>();
        m_engine->setMasterGain(-6);
        if (!m_engine->start()) {
            std::fprintf(stderr, "kellings: no sound output, playing silently\n");
            m_engine.reset();
            return;
        }
        using QtFM::Category;
        using QtFM::Patch;
        m_fx[int(Sfx::Click)] = Patch::generate(Category::Blip, 8);
        m_fx[int(Sfx::Assign)] = Patch::generate(Category::Pickup, 3);
        m_fx[int(Sfx::Deny)] = Patch::generate(Category::Hit, 2);
        m_fx[int(Sfx::Hatch)] = Patch::generate(Category::PowerUp, 4);
        m_fx[int(Sfx::Cheers)] = Patch::generate(Category::Pickup, 7);
        m_fx[int(Sfx::Pop)] = Patch::generate(Category::Explosion, 6);
        m_fx[int(Sfx::Splash)] = Patch::generate(Category::Hit, 11);
        m_fx[int(Sfx::Oi)] = Patch::generate(Category::Blip, 3);
        m_fx[int(Sfx::Win)] = Patch::generate(Category::PowerUp, 9);
        m_fx[int(Sfx::Lose)] = Patch::generate(Category::Hit, 4);
    }
    ~Sound() { if (m_engine) m_engine->stop(); }
    void play(Sfx s) { if (m_engine && m_fx[int(s)]) m_engine->play(*m_fx[int(s)]); }

private:
    std::unique_ptr<QtFM::Engine> m_engine;
    std::array<std::optional<QtFM::Patch>, 10> m_fx;
};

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
    Window(Game &game, bool sound) : m_game(game), m_sound(sound) {
        setTitle("Kellings");
        resize(Game::SW * 3, Game::SH * 3);
        m_game.sound = [this](Sfx s) { m_sound.play(s); };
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
        if (auto k = mapKey(e->key())) m_game.keyDown(*k);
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
    // The largest whole-pixel scale that fits, centred; a window smaller than the game shrinks it.
    QRect target() const {
        const int s = std::max(1, std::min(width() / Game::SW, height() / Game::SH));
        const int w = Game::SW * s, h = Game::SH * s;
        return QRect((width() - w) / 2, (height() - h) / 2, w, h);
    }
    QPointF toGame(const QPointF &pos) const {
        const QRect r = target();
        return QPointF((pos.x() - r.x()) * Game::SW / r.width(), (pos.y() - r.y()) * Game::SH / r.height());
    }

    Game &m_game;
    Sound m_sound;
    QTimer m_timer;
};

} // namespace

int main(int argc, char **argv) {
    for (int i = 1; i < argc; ++i)
        if (std::string_view(argv[i]) == "--shot") ::setenv("QT_QPA_PLATFORM", "offscreen", 0);
    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName("open-nt");
    QCoreApplication::setApplicationName("kellings");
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

    Game game;
    QSettings settings;
    game.loadProgress = [&] { return settings.value("medals").toString().toStdString(); };
    game.saveProgress = [&](const std::string &s) { settings.setValue("medals", QString::fromStdString(s)); settings.sync(); };
    game.start();
    if (level >= 0) game.playLevel(level);
    Window window(game, !parser.isSet(silentOpt));
    window.show();
    return app.exec();
}
