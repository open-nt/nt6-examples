// MIT License - see LICENSE
//
// Renders the pictures of the "Using Nt Quick" guide: every QML document in scenes/ becomes a PNG of the size of its
// root item, in the folder of the same name. Scenes that declare `property bool dark` are drawn twice, as
// <name>-light.png and <name>-dark.png. `property int settle` is how long a scene runs before it is drawn (ms).
//
// Usage: render_quick <output folder> [name...]     (in a checkout of Nt: render_quick doc/images)
#include <QtCore/QDir>
#include <QtCore/QElapsedTimer>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QThread>
#include <QtGui/QImage>
#include <QtQml/QQmlComponent>
#include <QtQml/QQmlEngine>
#include <QtQuick/QQuickItem>
#include <QtQuick/QQuickView>
#include <QtWidgets/QApplication>

#include <cstdio>
#include <memory>

#ifndef SCENES_DIR
#define SCENES_DIR "scenes"
#endif

static void run(int msecs) {
    QElapsedTimer timer;
    timer.start();
    do {
        QCoreApplication::processEvents();
        QThread::msleep(5);
    } while (timer.elapsed() < msecs);
}

// Draws `file` to `output`; `dark` is set when the scene has that property. Returns false when it cannot.
static bool render(const QString &file, const QString &output, bool dark, bool *hasDark) {
    QQuickView view;
    QQmlComponent component(view.engine(), QUrl::fromLocalFile(file));
    std::unique_ptr<QObject> object(component.create());
    auto *root = qobject_cast<QQuickItem *>(object.get());
    if (!root) {
        std::fprintf(stderr, "%s\n", qPrintable(component.errorString()));
        return false;
    }
    *hasDark = root->property("dark").isValid();
    if (*hasDark)
        root->setProperty("dark", dark);
    view.resize(int(root->width()), int(root->height()));
    root->setParentItem(view.contentItem());
    view.show();
    const QVariant settle = root->property("settle");
    run(settle.isValid() ? settle.toInt() : 60);
    // A scene opens its popups when `ready` is set, once it has a window.
    if (root->property("ready").isValid()) {
        root->setProperty("ready", true);
        run(400);
    }
    const QImage image = view.grabWindow();
    const bool saved = QDir().mkpath(QFileInfo(output).path()) && image.save(output);
    std::printf("%s %s %dx%d\n", saved ? "wrote" : "FAILED", qPrintable(output), image.width(), image.height());
    return saved;
}

int main(int argc, char **argv) {
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM"))
        qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    const QStringList args = app.arguments();
    if (args.size() < 2) {
        std::fprintf(stderr, "usage: render_quick <output folder> [name...]\n");
        return 2;
    }
    QFont font(QStringLiteral("Noto Sans"));
    font.setPixelSize(13);
    QApplication::setFont(font);

    // What the file dialog of dialog-file.qml lists.
    QDir routes(QDir::temp().filePath(QStringLiteral("nt-render-routes")));
    const bool madeRoutes = !routes.exists();
    routes.mkpath(QStringLiteral("Archive"));
    for (const char *name : {"coast.gpx", "harbour.gpx", "ridge-walk.gpx", "survey.kml", "valley.gpx"}) {
        QFile file(routes.filePath(QLatin1String(name)));
        if (!file.exists() && !file.open(QIODevice::WriteOnly))
            std::fprintf(stderr, "cannot write %s\n", qPrintable(file.fileName()));
    }

    bool ok = true;
    const QDir scenes(QStringLiteral(SCENES_DIR));
    for (const QString &folder : scenes.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name)) {
        const QDir dir(scenes.filePath(folder));
        for (const QString &name : dir.entryList({QStringLiteral("*.qml")}, QDir::Files, QDir::Name)) {
            const QString base = QFileInfo(name).completeBaseName();
            if (base.at(0).isUpper() || (args.size() > 2 && !args.mid(2).contains(base)))
                continue; // a type that scenes share, or not asked for
            const QString out = QDir(args.at(1)).filePath(folder + QLatin1Char('/') + base);
            bool hasDark = false;
            const QString first = out + QStringLiteral(".png");
            ok = render(dir.filePath(name), first, false, &hasDark) && ok;
            if (hasDark) {
                QFile::remove(out + QStringLiteral("-light.png"));
                QFile::rename(first, out + QStringLiteral("-light.png"));
                ok = render(dir.filePath(name), out + QStringLiteral("-dark.png"), true, &hasDark) && ok;
            }
        }
    }
    if (madeRoutes)
        routes.removeRecursively();
    return ok ? 0 : 1;
}
