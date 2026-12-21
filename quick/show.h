// MIT License - see LICENSE
#pragma once

#include <QtCore/QTimer>
#include <QtCore/QUrl>
#include <QtGui/QGuiApplication>
#include <QtGui/QImage>
#include <QtQuick/QQuickView>

#include <cstdio>

// Shows qrc:/<name>.qml in a window until it is closed. With `--grab file` it runs for two seconds, writes a picture
// of the window and ends.
inline int showDocument(int argc, char **argv, const QString &name, const QString &title) {
    QGuiApplication app(argc, argv);
    const QStringList args = QCoreApplication::arguments();
    const qsizetype grab = args.indexOf(QStringLiteral("--grab"));
    if (grab >= 0 && grab + 1 >= args.size()) {
        std::fprintf(stderr, "--grab needs the name of a picture\n");
        return 2;
    }

    QQuickView view;
    view.setTitle(title);
    view.setResizeMode(QQuickView::SizeRootObjectToView);
    view.setSource(QUrl(QStringLiteral("qrc:/") + name + QStringLiteral(".qml")));
    if (view.status() != QQuickView::Ready)
        return 1; // the errors have been printed
    view.show();
    if (grab >= 0) {
        QTimer::singleShot(2000, &view,
                           [&] { QCoreApplication::exit(view.grabWindow().save(args.at(grab + 1)) ? 0 : 1); });
    }
    return app.exec();
}
