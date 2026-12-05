// MIT License - see LICENSE
//
// The desktop platform of Kellings: Nt FM makes the sound effects and QSettings keeps the medals.
#include "platform.h"

#include <QtCore>
#include <QtFM>

#include <array>
#include <cstdio>
#include <memory>
#include <optional>

namespace kellings {
namespace {

using kl::Sfx;

// The sound effects, made by the FM synthesizer of Nt FM from a category and a seed.
class Sound {
public:
    Sound() {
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

std::unique_ptr<Sound> g_sound;
std::unique_ptr<QSettings> g_settings;

} // namespace

void platformInit(bool sound) {
    QCoreApplication::setOrganizationName("open-nt");
    QCoreApplication::setApplicationName("kellings");
    g_settings = std::make_unique<QSettings>();
    if (sound) g_sound = std::make_unique<Sound>();
    QObject::connect(qApp, &QCoreApplication::aboutToQuit, [] { g_sound.reset(); });
}

void platformPlay(Sfx effect) { if (g_sound) g_sound->play(effect); }

std::string platformLoad() { return g_settings->value("medals").toString().toStdString(); }

void platformSave(const std::string &medals) {
    g_settings->setValue("medals", QString::fromStdString(medals));
    g_settings->sync();
}

void platformSoundChanged(bool) {}

} // namespace kellings
