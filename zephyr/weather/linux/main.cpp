// MIT License - see LICENSE
//
// The weather station in a window on the desktop: the same QML and network code as on the board. The engine draws into
// memory (the headless platform of Nt Quick Ultralite); the window shows that picture and turns the mouse into touches.
#include "WeatherScreen.h"
#include "client.h"

#include <QtCore/QElapsedTimer>
#include <QtCore/QTimer>
#include <QtGui/QGuiApplication>
#include <QtGui/QImage>
#include <QtGui/QMouseEvent>
#include <QtGui/QPainter>
#include <QtGui/QScreen>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>
#include <platform/headless.h>
#include <qul/application.h>
#include <qul/qul.h>

#include <algorithm>
#include <cstring>

namespace Headless = Qul::Platform::Headless;

namespace {

constexpr int panelWidth = 720;
constexpr int panelHeight = 1280;

class Panel : public QWidget {
public:
    Panel() : m_picture(panelWidth, panelHeight, QImage::Format_RGB32) {
        m_picture.fill(Qt::black);
        setWindowTitle(QStringLiteral("Nt Weather"));
        // The size of the panel, or less on a screen that is not as high.
        const int available = QGuiApplication::primaryScreen()->availableGeometry().height();
        const int height = std::min(panelHeight, available * 85 / 100);
        resize(height * panelWidth / panelHeight, height);
        m_clock.start();
        m_frames.setInterval(16);
        QObject::connect(&m_frames, &QTimer::timeout, this, [this] { step(); });
        m_frames.start();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.fillRect(rect(), Qt::black);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        painter.drawImage(target(), m_picture);
    }
    void mousePressEvent(QMouseEvent *event) override { touch(event, true); }
    void mouseMoveEvent(QMouseEvent *event) override { touch(event, true); }
    void mouseReleaseEvent(QMouseEvent *event) override { touch(event, false); }

private:
    // Where the picture goes: as large as fits, in its own proportions.
    QRectF target() const {
        const double scale = std::min(double(width()) / panelWidth, double(height()) / panelHeight);
        const double w = panelWidth * scale;
        const double h = panelHeight * scale;
        return QRectF((width() - w) / 2, (height() - h) / 2, w, h);
    }

    void touch(const QMouseEvent *event, bool pressed) {
        const QRectF t = target();
        const QPointF p = event->position();
        Headless::touch(int((p.x() - t.x()) * panelWidth / t.width()), int((p.y() - t.y()) * panelHeight / t.height()),
                        pressed);
        step();
    }

    // Moves the engine's clock to now, and repaints if that changed the picture.
    void step() {
        Headless::advance(uint64_t(m_clock.restart()));
        const uchar *frame = Headless::frameBuffer();
        const size_t line = size_t(panelWidth) * 4;
        bool changed = false;
        for (int y = 0; frame && y < panelHeight; ++y) {
            const uchar *from = frame + y * Headless::bytesPerLine();
            if (std::memcmp(m_picture.constScanLine(y), from, line) != 0) {
                std::memcpy(m_picture.scanLine(y), from, line);
                changed = true;
            }
        }
        if (changed)
            update();
    }

    QImage m_picture;
    QElapsedTimer m_clock;
    QTimer m_frames;
};

} // namespace

int main(int argc, char **argv) {
    QApplication qt(argc, argv);
    QCoreApplication::setOrganizationName("Nt");
    QCoreApplication::setApplicationName("weather");

    Headless::setScreen(panelWidth, panelHeight, Qul::PixelFormat_RGB32);
    Qul::initHardware();
    Qul::initPlatform();
    static Qul::Application app;
    static WeatherScreen screen;
    startClient(ClientThread::Caller);
    Weather::instance().start(loadPlace());
    app.setRootItem(&screen);

    Panel panel;
    panel.show();
    return QApplication::exec();
}
