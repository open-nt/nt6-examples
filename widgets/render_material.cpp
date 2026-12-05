// MIT License - see LICENSE
/*!
    \page render-material.html
    \title Rendering Material 3 Expressive
    \brief Renders the widgets of Nt Widgets in the Material 3 Expressive style (QMaterialStyle) to PNG files.

    Renders the widgets of Nt Widgets in the Material 3 Expressive style (QMaterialStyle) to PNG files: the pictures
    of the "Material 3 Expressive" page of the reference documentation. It needs no display, since it paints with
    QWidget::render() on the offscreen platform.

    \badcode
    render_material <directory>      writes <directory>/material3/<name>.png
    \endcode

    The icons are drawn here with QPainter, so that the pictures hold nothing of Google's icons (which are Apache
    2.0, in the NtMaterialSymbols package, while the documentation is MIT). The style tints an icon of one color as
    Material does, so these plain black shapes come out in the colors of the scheme.

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target render_material
    build/render_material
    \endcode

    \section1 Classes used

    QAction, QApplication, QCalendarWidget, QChar, QCheckBox, QColor, QComboBox, QCoreApplication, QDate, QDateEdit,
    QDialog, QDialogButtonBox, QEvent, QFont, QFrame, QGroupBox, QHBoxLayout, QIcon, QImage, QKeyEvent,
    QKeySequence, QLabel, QLatin1String, QLineEdit, QListWidget, QListWidgetItem, QMainWindow, QMaterialStyle,
    QMenu, QMessageBox, QPainter, QPainterPath, QPen, QPixmap, QPlainTextEdit, QPoint, QPointF, QPolygonF,
    QProgressBar, QPushButton, QRadioButton, QRect, QRectF, QScrollArea, QSize, QSlider, QSpinBox, QStatusBar,
    QString, QStyleHints, QTabBar, QTabWidget, QTime, QTimeEdit, QToolBar, QToolButton, QToolTip, QVBoxLayout,
    QVariantList, QWidget.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/widgets/render_material.cpp}{widgets/render_material.cpp}
*/
#include <QApplication>
#include <QCalendarWidget>
#include <QCheckBox>
#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QIcon>
#include <QImage>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QMaterialStyle>
#include <QMenu>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QSlider>
#include <QSpinBox>
#include <QStatusBar>
#include <QStyleHints>
#include <QTabBar>
#include <QTabWidget>
#include <QTime>
#include <QTimeEdit>
#include <QToolBar>
#include <QToolButton>
#include <QToolTip>
#include <QVBoxLayout>
#include <QWidget>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <string>
#include <vector>

#include <sys/stat.h>

namespace {

constexpr int kScale = 2; // pixels of the picture per unit of the widgets
const QColor kViolet(0x67, 0x50, 0xa4);
std::string g_directory;

// ---- The style ----

void useStyle(const QColor &seed = kViolet, Qt::ColorScheme scheme = Qt::ColorScheme::Light) {
    auto *style = new QMaterialStyle(seed);
    style->setColorScheme(scheme);
    style->setMotionEnabled(false); // pictures of the state at rest, not of a moment in a transition
    QApplication::setStyle(style);
}

// ---- Icons of one color, drawn on a grid of 24 as Material's are ----

QIcon icon(const char *name) {
    // Drawn at the scale of the pictures, so that the style can scale it down for a smaller icon.
    QPixmap pixmap(24 * kScale, 24 * kScale);
    pixmap.fill(Qt::transparent);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(kScale, kScale);
    p.setPen(Qt::NoPen);
    p.setBrush(Qt::black);
    const std::string n = name;
    QPainterPath path;
    if (n == "plus") {
        path.addRect(11, 5, 2, 14);
        path.addRect(5, 11, 14, 2);
    } else if (n == "menu") {
        for (int y : {6, 11, 16})
            path.addRect(3, y, 18, 2);
    } else if (n == "more") {
        for (int y : {6, 12, 18})
            path.addEllipse(QPointF(12, y), 2, 2);
    } else if (n == "back") {
        p.setPen(QPen(Qt::black, 2, Qt::SolidLine, Qt::SquareCap, Qt::MiterJoin));
        p.setBrush(Qt::NoBrush);
        p.drawLine(QPointF(5, 12), QPointF(20, 12));
        p.drawPolyline(QPolygonF({QPointF(11, 6), QPointF(5, 12), QPointF(11, 18)}));
    } else if (n == "search") {
        p.setPen(QPen(Qt::black, 2));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QPointF(10, 10), 5.5, 5.5);
        p.setPen(QPen(Qt::black, 2.4, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(14.5, 14.5), QPointF(20, 20));
    } else if (n == "star") {
        QPolygonF star;
        for (int i = 0; i < 10; ++i) {
            const double r = i % 2 ? 4.2 : 9.5;
            const double a = -M_PI / 2 + i * M_PI / 5;
            star << QPointF(12 + r * std::cos(a), 12.5 + r * std::sin(a));
        }
        path.addPolygon(star);
    } else if (n == "heart") {
        path.moveTo(12, 20);
        path.cubicTo(4, 14, 2, 10, 4, 7);
        path.cubicTo(6, 4, 10, 4, 12, 7.5);
        path.cubicTo(14, 4, 18, 4, 20, 7);
        path.cubicTo(22, 10, 20, 14, 12, 20);
    } else if (n == "home") {
        path.addPolygon(QPolygonF({QPointF(12, 3.5), QPointF(21, 11), QPointF(18.5, 11), QPointF(18.5, 20),
                                   QPointF(14, 20), QPointF(14, 14), QPointF(10, 14), QPointF(10, 20), QPointF(5.5, 20),
                                   QPointF(5.5, 11), QPointF(3, 11), QPointF(12, 3.5)}));
    } else if (n == "person") {
        path.addEllipse(QPointF(12, 8), 4, 4);
        path.addRoundedRect(QRectF(4, 14, 16, 6), 3, 3);
    } else if (n == "inbox") {
        path.addRoundedRect(QRectF(3, 4, 18, 16), 2, 2);
        QPainterPath slot;
        slot.addRect(5, 6, 14, 8);
        path = path.subtracted(slot);
        QPainterPath dip;
        dip.addRoundedRect(QRectF(8.5, 12, 7, 3.5), 1.5, 1.5);
        path = path.subtracted(dip);
    } else if (n == "settings") {
        QPolygonF gear;
        for (int i = 0; i < 32; ++i) {
            const double r = (i / 2) % 2 ? 9.5 : 7.2;
            const double a = i * M_PI / 16;
            gear << QPointF(12 + r * std::cos(a), 12 + r * std::sin(a));
        }
        path.addPolygon(gear);
        QPainterPath hole;
        hole.addEllipse(QPointF(12, 12), 3, 3);
        path = path.subtracted(hole);
    } else if (n == "share") {
        p.setPen(QPen(Qt::black, 1.6));
        p.drawLine(QPointF(17, 6), QPointF(7, 12));
        p.drawLine(QPointF(7, 12), QPointF(17, 18));
        p.setPen(Qt::NoPen);
        path.addEllipse(QPointF(17, 5.5), 3, 3);
        path.addEllipse(QPointF(6.5, 12), 3, 3);
        path.addEllipse(QPointF(17, 18.5), 3, 3);
    } else if (n == "edit") {
        path.addPolygon(QPolygonF(
            {QPointF(4, 20), QPointF(4, 16.5), QPointF(15, 5.5), QPointF(18.5, 9), QPointF(7.5, 20), QPointF(4, 20)}));
        path.addPolygon(
            QPolygonF({QPointF(16, 4.5), QPointF(17.5, 3), QPointF(21, 6.5), QPointF(19.5, 8), QPointF(16, 4.5)}));
    } else if (n == "bold" || n == "italic" || n == "underline") {
        QFont font = p.font();
        font.setPixelSize(17);
        font.setBold(n == "bold");
        font.setItalic(n == "italic");
        font.setUnderline(n == "underline");
        p.setFont(font);
        p.setPen(Qt::black);
        p.drawText(QRectF(0, 0, 24, 24), Qt::AlignCenter,
                   QString::fromLatin1(n == "bold"     ? "B"
                                       : n == "italic" ? "I"
                                                       : "U"));
    } else if (n == "volume") {
        path.addPolygon(QPolygonF({QPointF(3, 9), QPointF(7, 9), QPointF(12, 4), QPointF(12, 20), QPointF(7, 15),
                                   QPointF(3, 15), QPointF(3, 9)}));
        p.setPen(QPen(Qt::black, 2));
        p.setBrush(Qt::NoBrush);
        p.drawArc(QRectF(9, 8, 8, 8), -60 * 16, 120 * 16);
        p.drawArc(QRectF(7, 4.5, 14, 15), -60 * 16, 120 * 16);
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::black);
    } else if (n == "chevron") {
        p.setPen(QPen(Qt::black, 2));
        p.setBrush(Qt::NoBrush);
        p.drawPolyline(QPolygonF({QPointF(9, 6), QPointF(15, 12), QPointF(9, 18)}));
    } else if (n == "event") {
        path.addRoundedRect(QRectF(3, 5, 18, 16), 2, 2);
        QPainterPath inside;
        inside.addRect(5, 10, 14, 9);
        path = path.subtracted(inside);
        path.addRect(7, 2, 2, 5);
        path.addRect(15, 2, 2, 5);
        path.addRect(13, 13, 4, 4);
    }
    p.drawPath(path);
    p.end();
    return QIcon(pixmap);
}

// A picture of a person: a circle of a color of its own with an initial, so that it is not tinted.
QIcon avatar(QChar initial, const QColor &color) {
    QPixmap pixmap(40 * kScale, 40 * kScale);
    pixmap.fill(Qt::transparent);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(kScale, kScale);
    p.setPen(Qt::NoPen);
    p.setBrush(color);
    p.drawEllipse(QRectF(0, 0, 40, 40));
    QFont font = p.font();
    font.setPixelSize(18);
    font.setBold(true);
    p.setFont(font);
    p.setPen(Qt::white);
    p.drawText(QRectF(0, 0, 40, 40), Qt::AlignCenter, QString(initial));
    return QIcon(pixmap);
}

// ---- Pictures ----

// Makes the corners of `image` round, as the android platform does for a dialog's window, with a radius in pixels;
// the bottom corners of a bottom sheet and the left ones of a drawer, against the edge, stay square.
void roundCorners(QImage &image, double radius, bool squareBottom, bool squareLeft) {
    const int w = image.width();
    const int h = image.height();
    for (int y = 0; y < h; ++y) {
        auto *line = reinterpret_cast<uint32_t *>(image.scanLine(y));
        const double dy = radius - (squareBottom ? y + 0.5 : std::min(y + 0.5, h - y - 0.5));
        if (dy <= 0)
            continue;
        for (int x = 0; x < w; ++x) {
            const double fromRight = w - x - 0.5;
            const double dx = radius - (squareLeft ? fromRight : std::min(x + 0.5, fromRight));
            if (dx <= 0)
                continue;
            const double covered = std::clamp(radius - std::hypot(dx, dy) + 0.5, 0.0, 1.0);
            const uint32_t p = line[x];
            auto scale = [covered](uint32_t c) { return static_cast<uint32_t>(std::lround(c * covered)); };
            line[x] =
                scale(p >> 24) << 24 | scale((p >> 16) & 0xff) << 16 | scale((p >> 8) & 0xff) << 8 | scale(p & 0xff);
        }
    }
}

// Shows `window` at the top left of the screen, gives the focus to `focus` (or to nothing), and writes its picture.
// Pop-ups that are children of the window are painted where they are on the screen, so the window must be at 0, 0.
// Windows of their own (dialogs and sheets) in `over` are painted on top, over the scrim of black at 32 percent that
// Android dims the window behind them with, at the place where they are on the screen.
bool picture(QWidget &window, const char *name, QWidget *focus = nullptr, const std::function<void()> &afterShow = {},
             const std::vector<QWidget *> &over = {}) {
    window.move(0, 0);
    window.show();
    QCoreApplication::processEvents();
    if (QWidget *current = window.focusWidget())
        current->clearFocus();
    if (focus)
        focus->setFocus();
    if (afterShow)
        afterShow();
    for (int i = 0; i < 3; ++i)
        QCoreApplication::processEvents();
    QImage image(window.size() * kScale, QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(kScale);
    image.fill(0u);
    window.render(&image);
    if (!over.empty()) {
        {
            QPainter scrim(&image);
            scrim.fillRect(QRect(QPoint(0, 0), window.size()), QColor(0, 0, 0, 82));
        }
        for (QWidget *top : over) {
            if (!top->isVisible())
                continue;
            // The android platform rounds the corners of the window as the style asks; the corners of a sheet that
            // touch the edge of the window stay square.
            QImage own(top->size() * kScale, QImage::Format_ARGB32_Premultiplied);
            own.setDevicePixelRatio(kScale);
            own.fill(0u);
            top->render(&own);
            // Material's corners: 28 for a dialog or a sheet (extra large), 16 for a drawer.
            const QString sheet = top->property("materialSheet").toString();
            const double radius = sheet == QLatin1String("drawer") ? 16 : 28;
            roundCorners(own, radius * kScale, sheet == QLatin1String("bottom"), sheet == QLatin1String("drawer"));
            QPainter painter(&image);
            painter.drawImage(QPointF(top->geometry().topLeft() - window.geometry().topLeft()), own);
        }
    }
    const std::string path = g_directory + "/material3/" + name + ".png";
    const bool ok = image.save(QString::fromStdString(path), "PNG");
    if (ok)
        std::printf("%s  %dx%d\n", path.c_str(), image.width(), image.height());
    else
        std::fprintf(stderr, "render_material: cannot write %s\n", path.c_str());
    window.hide();
    return ok;
}

// A window with a vertical layout of rows, 16 from its edges.
QWidget *page(int width, int spacing = 12) {
    auto *window = new QWidget;
    window->resize(width, 10);
    auto *layout = new QVBoxLayout(window);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(spacing);
    return window;
}

QVBoxLayout *column(QWidget *window) { return static_cast<QVBoxLayout *>(window->layout()); }

// A row of widgets, with what is left over at its end.
QHBoxLayout *row(QWidget *window, std::initializer_list<QWidget *> widgets, int spacing = 8) {
    auto *line = new QHBoxLayout;
    line->setSpacing(spacing);
    for (QWidget *w : widgets)
        line->addWidget(w, 0, Qt::AlignVCenter);
    line->addStretch(1);
    column(window)->addLayout(line);
    return line;
}

QLabel *caption(const QString &text, QWidget *parent) {
    auto *label = new QLabel(text, parent);
    QFont font = label->font();
    font.setPixelSize(12);
    label->setFont(font);
    return label;
}

void fit(QWidget *window, int width) { window->resize(width, window->sizeHint().height()); }

QPushButton *button(const QString &text, const char *kind, QWidget *parent) {
    auto *b = new QPushButton(text, parent);
    if (kind)
        b->setProperty("materialButton", QString::fromLatin1(kind));
    return b;
}

// ---- The widgets ----

bool schemes() {
    bool ok = true;
    const std::pair<const char *, QColor> seeds[] = {
        {"violet", kViolet}, {"green", QColor(0x00, 0x6c, 0x4c)}, {"orange", QColor(0xb3, 0x59, 0x00)}};
    for (const auto &[seedName, seed] : seeds) {
        for (bool dark : {false, true}) {
            useStyle(seed, dark ? Qt::ColorScheme::Dark : Qt::ColorScheme::Light);
            QWidget &w = *page(300);
            auto *field = new QLineEdit("Hazel", &w);
            field->setProperty("materialLabel", "Name");
            column(&w)->addWidget(field);
            row(&w, {button("Filled", "filled", &w), button("Tonal", "tonal", &w), button("Outlined", "outlined", &w)});
            auto *check = new QCheckBox("Check box", &w);
            check->setChecked(true);
            auto *toggle = new QCheckBox("Switch", &w);
            toggle->setProperty("materialSwitch", true);
            toggle->setChecked(true);
            row(&w, {check, toggle}, 24);
            auto *slider = new QSlider(Qt::Horizontal, &w);
            slider->setValue(60);
            column(&w)->addWidget(slider);
            fit(&w, 300);
            const std::string name = std::string("scheme-") + seedName + (dark ? "-dark" : "-light");
            ok = picture(w, name.c_str()) && ok;
            delete &w;
        }
    }
    useStyle();
    return ok;
}

bool buttons() {
    QWidget &w = *page(400);
    row(&w, {button("Filled", "filled", &w), button("Tonal", "tonal", &w), button("Outlined", "outlined", &w)});
    auto *disabled = button("Disabled", "filled", &w);
    disabled->setEnabled(false);
    auto *withIcon = button("Edit", "tonal", &w);
    withIcon->setIcon(icon("edit"));
    row(&w, {button("Elevated", "elevated", &w), button("Text", "text", &w), withIcon, disabled});
    fit(&w, 400);
    return picture(w, "buttons");
}

bool buttonSizes() {
    QWidget &w = *page(10);
    auto *line = row(&w, {});
    const std::pair<const char *, const char *> sizes[] = {
        {"extraSmall", "XS"}, {"small", "S"}, {"medium", "M"}, {"large", "L"}, {"extraLarge", "XL"}};
    for (const auto &[size, text] : sizes) {
        auto *b = button(QString::fromLatin1(text), "filled", &w);
        b->setProperty("materialButtonSize", QString::fromLatin1(size));
        b->setIcon(icon("star"));
        line->insertWidget(line->count() - 1, b, 0, Qt::AlignBottom);
    }
    w.resize(w.sizeHint());
    return picture(w, "button-sizes");
}

bool buttonShapes() {
    QWidget &w = *page(10);
    auto shape = [&](const char *text, bool square, bool checked) {
        auto *b = button(QString::fromLatin1(text), "tonal", &w);
        b->setProperty("materialButtonSize", "medium");
        if (square)
            b->setProperty("materialButtonShape", "square");
        b->setCheckable(true);
        b->setChecked(checked);
        return b;
    };
    row(&w, {shape("Round", false, false), shape("Checked", false, true)});
    row(&w, {shape("Square", true, false), shape("Checked", true, true)});
    w.resize(w.sizeHint());
    return picture(w, "button-shapes");
}

bool fabs() {
    QWidget &w = *page(10);
    auto *plain = button(QString(), "fab", &w);
    auto *star = button(QString(), "fab", &w);
    star->setIcon(icon("star"));
    auto *extended = button("Compose", "fab", &w);
    extended->setIcon(icon("edit"));
    row(&w, {plain, star, extended}, 16);
    w.resize(w.sizeHint());
    return picture(w, "fab");
}

bool fabMenu() {
    auto *w = new QWidget;
    w->resize(260, 330);
    auto *fab = button(QString(), "fab", w);
    fab->setIcon(icon("plus"));
    auto *menu = new QMenu(w);
    menu->addAction(icon("edit"), "Note");
    menu->addAction(icon("person"), "Contact");
    menu->addAction(icon("event"), "Event");
    fab->setMenu(menu);
    fab->resize(fab->sizeHint());
    fab->move(w->width() - fab->width() - 16, w->height() - fab->height() - 16);
    return picture(*w, "fab-menu", nullptr, [fab] { fab->showMenu(); });
}

bool iconButtons() {
    QWidget &w = *page(10);
    auto make = [&](const char *kind, bool checked, const char *width = nullptr) {
        auto *b = new QToolButton(&w);
        b->setProperty("materialIconButton", QString::fromLatin1(kind));
        b->setIcon(icon("heart"));
        if (checked) {
            b->setCheckable(true);
            b->setChecked(true);
        }
        if (width) {
            b->setProperty("materialIconButtonWidth", QString::fromLatin1(width));
            b->setProperty("materialButtonSize", "medium");
        }
        return b;
    };
    row(&w, {make("standard", false), make("filled", false), make("tonal", false), make("outlined", false)}, 16);
    row(&w, {make("standard", true), make("filled", true), make("tonal", true), make("outlined", true)}, 16);
    row(&w, {make("filled", false, "narrow"), make("filled", false, "default"), make("filled", false, "wide")}, 16);
    w.resize(w.sizeHint());
    return picture(w, "icon-buttons");
}

bool buttonGroup() {
    QWidget &w = *page(10);
    auto *group = new QWidget(&w);
    group->setProperty("materialButtonGroup", "connected");
    auto *buttonsLayout = new QHBoxLayout(group);
    buttonsLayout->setContentsMargins(0, 0, 0, 0);
    for (const char *name : {"Day", "Week", "Month", "Year"}) {
        auto *period = new QPushButton(QString::fromLatin1(name), group);
        period->setCheckable(true);
        period->setAutoExclusive(true);
        period->setChecked(buttonsLayout->count() == 1);
        buttonsLayout->addWidget(period);
    }
    column(&w)->addWidget(group);
    w.resize(w.sizeHint());
    return picture(w, "button-group");
}

bool splitButton() {
    auto *w = new QWidget;
    w->resize(240, 170);
    auto *send = new QToolButton(w);
    send->setText("Send");
    send->setProperty("materialButton", "filled");
    auto *others = new QMenu(w);
    others->addAction("Send later");
    others->addAction("Save draft");
    send->setMenu(others);
    send->setPopupMode(QToolButton::MenuButtonPopup);
    send->resize(send->sizeHint());
    send->move(16, 16);
    return picture(*w, "split-button", nullptr, [send] { send->showMenu(); });
}

bool chips() {
    QWidget &w = *page(10);
    auto chip = [&](const char *kind, const QString &text) {
        auto *b = new QPushButton(text, &w);
        b->setProperty("materialChip", QString::fromLatin1(kind));
        return b;
    };
    auto *assist = chip("assist", "Share");
    assist->setIcon(icon("share"));
    auto *elevated = chip("assist", "Add to calendar");
    elevated->setIcon(icon("event"));
    elevated->setProperty("materialChipElevated", true);
    row(&w, {caption("Assist", &w), assist, elevated});
    auto *unread = chip("filter", "Unread");
    unread->setCheckable(true);
    unread->setChecked(true);
    auto *starred = chip("filter", "Starred");
    starred->setCheckable(true);
    row(&w, {caption("Filter", &w), unread, starred});
    auto *hazel = chip("input", "Hazel");
    hazel->setIcon(avatar('H', QColor(0x8d, 0x5b, 0x2e)));
    hazel->setProperty("materialChipAvatar", true);
    row(&w, {caption("Input", &w), hazel, chip("input", "Walnut")});
    row(&w, {caption("Suggestion", &w), chip("suggestion", "Sounds good"), chip("suggestion", "On my way")});
    // The captions the same width, so that the chips start in a column.
    for (QLabel *label : w.findChildren<QLabel *>())
        label->setFixedWidth(80);
    w.resize(w.sizeHint());
    return picture(w, "chips");
}

bool cards() {
    QWidget &w = *page(10, 16);
    auto *line = row(&w, {}, 16);
    for (const char *kind : {"filled", "elevated", "outlined"}) {
        auto *card = new QFrame(&w);
        card->setProperty("materialCard", QString::fromLatin1(kind));
        card->setFixedSize(150, 96);
        auto *contents = new QVBoxLayout(card);
        contents->setContentsMargins(16, 12, 16, 12);
        auto *title =
            new QLabel(QString::fromLatin1(kind).replace(0, 1, QString::fromLatin1(kind).left(1).toUpper()), card);
        QFont font = title->font();
        font.setPixelSize(16);
        title->setFont(font);
        contents->addWidget(title);
        contents->addWidget(caption("A card holds the\ncontents of one subject.", card));
        contents->addStretch(1);
        line->insertWidget(line->count() - 1, card);
    }
    auto *divider = new QFrame(&w);
    divider->setFrameShape(QFrame::HLine);
    column(&w)->addWidget(divider);
    auto *tappable = new QPushButton("An elevated card that can be clicked: a QPushButton", &w);
    tappable->setProperty("materialCard", "elevated");
    tappable->setMinimumHeight(64);
    column(&w)->addWidget(tappable);
    w.resize(w.sizeHint());
    return picture(w, "cards");
}

bool textFields() {
    QWidget &w = *page(560, 8);
    auto *grid = new QHBoxLayout;
    grid->setSpacing(16);
    column(&w)->addLayout(grid);
    auto *left = new QVBoxLayout;
    auto *right = new QVBoxLayout;
    left->setSpacing(8);
    right->setSpacing(8);
    grid->addLayout(left, 1);
    grid->addLayout(right, 1);

    auto *empty = new QLineEdit(&w);
    empty->setProperty("materialLabel", "Outlined");
    auto *filled = new QLineEdit("Hazelnut", &w);
    filled->setProperty("materialTextField", "filled");
    filled->setProperty("materialLabel", "Filled");
    auto *supporting = new QLineEdit("ross", &w);
    supporting->setProperty("materialLabel", "User name");
    supporting->setProperty("materialSupportingText", "Letters and digits only");
    auto *error = new QLineEdit("12 kg", &w);
    error->setProperty("materialTextField", "filled");
    error->setProperty("materialLabel", "Weight");
    error->setProperty("materialError", "Enter a number");
    for (QLineEdit *e : {empty, filled, supporting, error})
        left->addWidget(e);

    auto *icons = new QLineEdit("Ross", &w);
    icons->setProperty("materialLabel", "With icons");
    icons->addAction(icon("person"), QLineEdit::LeadingPosition);
    icons->addAction(icon("edit"), QLineEdit::TrailingPosition);
    auto *price = new QLineEdit("120", &w);
    price->setProperty("materialLabel", "Price");
    price->setProperty("materialPrefix", "$");
    price->setProperty("materialSuffix", "per year");
    auto *counter = new QLineEdit("A short note", &w);
    counter->setProperty("materialTextField", "filled");
    counter->setProperty("materialLabel", "Note");
    counter->setMaxLength(40);
    counter->setProperty("materialCounter", true);
    auto *disabled = new QLineEdit("Disabled", &w);
    disabled->setProperty("materialLabel", "Disabled");
    disabled->setEnabled(false);
    for (QLineEdit *e : {icons, price, counter, disabled})
        right->addWidget(e);
    left->addStretch(1);
    right->addStretch(1);
    fit(&w, 560);
    return picture(w, "text-fields", supporting);
}

bool searchBar() {
    QWidget &w = *page(360);
    auto *search = new QLineEdit(&w);
    search->setProperty("materialTextField", "search");
    search->setPlaceholderText("Search notes");
    QAction *me = search->addAction(avatar('R', QColor(0x38, 0x6a, 0x20)), QLineEdit::TrailingPosition);
    me->setProperty("materialAvatar", true);
    column(&w)->addWidget(search);
    auto *typed = new QLineEdit("walnut", &w);
    typed->setProperty("materialTextField", "search");
    typed->setClearButtonEnabled(true);
    column(&w)->addWidget(typed);
    fit(&w, 360);
    return picture(w, "search-bar");
}

bool textEdits() {
    QWidget &w = *page(520);
    auto *line = new QHBoxLayout;
    line->setSpacing(16);
    column(&w)->addLayout(line);
    auto *plain = new QPlainTextEdit("A QPlainTextEdit with its usual frame is an outlined field.", &w);
    plain->setFixedHeight(120);
    auto *field = new QPlainTextEdit("Leave it on the porch,\nbehind the plant pot.", &w);
    field->setProperty("materialTextField", "filled");
    field->setProperty("materialLabel", "Delivery note");
    field->setProperty("materialCounter", true);
    field->setProperty("materialMaxLength", 200);
    line->addWidget(plain, 1, Qt::AlignTop);
    line->addWidget(field, 1, Qt::AlignTop);
    w.resize(520, 170);
    return picture(w, "text-edits");
}

bool spinBoxes() {
    QWidget &w = *page(400);
    auto *spin = new QSpinBox(&w);
    spin->setRange(0, 99);
    spin->setValue(12);
    spin->setProperty("materialLabel", "Quantity");
    auto *date = new QDateEdit(QDate(2026, 11, 29), &w);
    date->setCalendarPopup(true);
    date->setProperty("materialLabel", "Due date");
    row(&w, {spin, date}, 16);
    spin->setMinimumWidth(170);
    date->setMinimumWidth(170);
    w.resize(w.sizeHint());
    return picture(w, "spin-boxes");
}

bool comboBoxes() {
    auto *w = new QWidget;
    w->resize(260, 320);
    auto *combo = new QComboBox(w);
    combo->addItems({"Walnut", "Pecan", "Chestnut", "Almond"});
    combo->setCurrentIndex(1);
    combo->setGeometry(16, 16, 228, combo->sizeHint().height());
    return picture(*w, "combo-box", nullptr, [combo] { combo->showPopup(); });
}

bool selection() {
    QWidget &w = *page(10, 0);
    auto *grid = new QHBoxLayout;
    grid->setSpacing(32);
    column(&w)->addLayout(grid);
    auto *checks = new QVBoxLayout;
    auto *radios = new QVBoxLayout;
    auto *switches = new QVBoxLayout;
    for (QVBoxLayout *l : {checks, radios, switches}) {
        l->setSpacing(0);
        grid->addLayout(l);
    }
    auto *off = new QCheckBox("Unchecked", &w);
    auto *on = new QCheckBox("Checked", &w);
    on->setChecked(true);
    auto *partly = new QCheckBox("Partly", &w);
    partly->setTristate(true);
    partly->setCheckState(Qt::PartiallyChecked);
    auto *disabledCheck = new QCheckBox("Disabled", &w);
    disabledCheck->setChecked(true);
    disabledCheck->setEnabled(false);
    for (QCheckBox *b : {off, on, partly, disabledCheck})
        checks->addWidget(b);

    auto *group = new QWidget(&w);
    auto *groupLayout = new QVBoxLayout(group);
    groupLayout->setContentsMargins(0, 0, 0, 0);
    groupLayout->setSpacing(0);
    auto *walnut = new QRadioButton("Walnut", group);
    walnut->setChecked(true);
    auto *pecan = new QRadioButton("Pecan", group);
    auto *almond = new QRadioButton("Almond", group);
    auto *disabledRadio = new QRadioButton("Disabled", group);
    disabledRadio->setEnabled(false);
    for (QRadioButton *b : {walnut, pecan, almond, disabledRadio})
        groupLayout->addWidget(b);
    radios->addWidget(group);

    for (int i = 0; i < 4; ++i) {
        static const char *names[] = {"Wi-Fi", "Bluetooth", "Location", "Disabled"};
        auto *s = new QCheckBox(QString::fromLatin1(names[i]), &w);
        s->setProperty("materialSwitch", true);
        s->setChecked(i % 2 == 0);
        s->setEnabled(i != 3);
        switches->addWidget(s);
    }
    for (QVBoxLayout *l : {checks, radios, switches})
        l->addStretch(1);
    w.resize(w.sizeHint());
    return picture(w, "selection", pecan);
}

bool sliders() {
    QWidget &w = *page(420, 8);
    auto add = [&](const QString &text, QSlider *slider) {
        auto *line = new QHBoxLayout;
        auto *label = caption(text, &w);
        label->setFixedWidth(96);
        line->addWidget(label);
        line->addWidget(slider, 1);
        column(&w)->addLayout(line);
    };
    for (const char *size : {"extraSmall", "small", "medium", "large", "extraLarge"}) {
        auto *s = new QSlider(Qt::Horizontal, &w);
        s->setProperty("materialSliderSize", QString::fromLatin1(size));
        s->setValue(55);
        if (std::string(size) == "large" || std::string(size) == "extraLarge" || std::string(size) == "medium")
            s->setProperty("materialSliderIcon", icon("volume"));
        add(QString::fromLatin1(size), s);
    }
    auto *steps = new QSlider(Qt::Horizontal, &w);
    steps->setRange(0, 5);
    steps->setTickInterval(1);
    steps->setTickPosition(QSlider::TicksBelow);
    steps->setValue(2);
    add("Ticks", steps);
    auto *centered = new QSlider(Qt::Horizontal, &w);
    centered->setProperty("materialSlider", "centered");
    centered->setRange(-50, 50);
    centered->setValue(20);
    add("centered", centered);
    auto *disabled = new QSlider(Qt::Horizontal, &w);
    disabled->setValue(40);
    disabled->setEnabled(false);
    add("Disabled", disabled);
    fit(&w, 420);
    return picture(w, "sliders");
}

bool sliderValue() {
    QWidget &w = *page(300);
    column(&w)->addSpacing(40); // the room over the slider that its value indicator is drawn in
    auto *slider = new QSlider(Qt::Horizontal, &w);
    slider->setRange(0, 100);
    slider->setValue(42);
    slider->setProperty("materialSliderValue", true);
    column(&w)->addWidget(slider);
    fit(&w, 300);
    // The indicator shows while the keys change the value.
    return picture(w, "slider-value", slider, [slider] {
        QKeyEvent press(QEvent::KeyPress, Qt::Key_Right, Qt::NoModifier);
        QCoreApplication::sendEvent(slider, &press);
    });
}

bool progress() {
    QWidget &w = *page(420, 16);
    auto bar = [&](const char *kind, int value) {
        auto *b = new QProgressBar(&w);
        if (kind)
            b->setProperty("materialProgress", QString::fromLatin1(kind));
        b->setTextVisible(false);
        if (value < 0)
            b->setRange(0, 0);
        else
            b->setValue(value);
        return b;
    };
    column(&w)->addWidget(bar(nullptr, 60));
    column(&w)->addWidget(bar("wavy", 60));
    row(&w, {bar("circular", 65), bar("circularWavy", 65), bar("loading", -1), bar("containedLoading", -1)}, 24);
    fit(&w, 420);
    return picture(w, "progress");
}

QIcon tabIcon(int i) {
    static const char *names[] = {"home", "inbox", "star", "settings"};
    return icon(names[i % 4]);
}

bool tabs() {
    QWidget &w = *page(400, 16);
    for (const char *kind : {"primary", "secondary"}) {
        auto *bar = new QTabBar(&w);
        bar->setExpanding(true);
        bar->setDrawBase(true);
        if (std::string(kind) == "secondary")
            bar->setProperty("materialTabBar", "secondary");
        for (const char *name : {"Flights", "Trips", "Explore"})
            bar->addTab(QString::fromLatin1(name));
        bar->setCurrentIndex(1);
        column(&w)->addWidget(bar);
    }
    fit(&w, 400);
    return picture(w, "tabs");
}

QTabWidget *destinations(QWidget *parent, QTabWidget::TabPosition position, const char *kind) {
    auto *tabs = new QTabWidget(parent);
    tabs->setTabPosition(position);
    tabs->tabBar()->setProperty("materialTabBar", QString::fromLatin1(kind));
    int i = 0;
    for (const char *name : {"Home", "Inbox", "Starred", "Settings"}) {
        auto *content = new QLabel(QString::fromLatin1("The %1 page").arg(QString::fromLatin1(name)));
        content->setAlignment(Qt::AlignCenter);
        tabs->addTab(content, tabIcon(i++), QString::fromLatin1(name));
    }
    tabs->setCurrentIndex(1);
    tabs->tabBar()->setProperty("materialBadges", QVariantList{false, 12, true, false});
    return tabs;
}

bool navigationBar() {
    auto *w = new QWidget;
    w->resize(400, 200);
    auto *layout = new QVBoxLayout(w);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(destinations(w, QTabWidget::South, "navigationBar"));
    return picture(*w, "navigation-bar");
}

bool navigationRail(const char *kind, const char *name) {
    auto *w = new QWidget;
    w->resize(std::string(kind) == "navigationRail" ? 400 : 480, std::string(kind) == "navigationRail" ? 470 : 330);
    auto *layout = new QVBoxLayout(w);
    layout->setContentsMargins(0, 0, 0, 0);
    QTabWidget *tabs = destinations(w, QTabWidget::West, kind);
    if (std::string(kind) == "navigationRail") {
        auto *corner = new QWidget;
        auto *cornerLayout = new QVBoxLayout(corner);
        cornerLayout->setContentsMargins(0, 0, 0, 0);
        cornerLayout->setSpacing(4);
        auto *menuButton = new QToolButton;
        menuButton->setProperty("materialIconButton", "standard");
        menuButton->setIcon(icon("menu"));
        auto *fab = button(QString(), "fab", nullptr);
        fab->setIcon(icon("edit"));
        cornerLayout->addWidget(menuButton, 0, Qt::AlignHCenter);
        cornerLayout->addWidget(fab, 0, Qt::AlignHCenter);
        tabs->setCornerWidget(corner, Qt::TopLeftCorner);
    }
    layout->addWidget(tabs);
    return picture(*w, name);
}

QToolBar *appBar(const char *kind, const QString &title, QWidget *parent) {
    auto *bar = new QToolBar(parent);
    bar->setProperty("materialToolBar", QString::fromLatin1(kind));
    bar->setWindowTitle(title);
    bar->addAction(icon("back"), "Back");
    bar->addSeparator(); // the title goes here
    bar->addAction(icon("search"), "Search");
    bar->addAction(icon("more"), "More");
    return bar;
}

bool appBars() {
    QWidget &w = *page(400, 16);
    column(&w)->setContentsMargins(0, 0, 0, 0);
    auto *small = appBar("appBar", "Small app bar", &w);
    auto *subtitled = appBar("appBar", "Inbox", &w);
    subtitled->setProperty("materialSubtitle", "24 unread");
    subtitled->setProperty("materialTitleAlignment", "center");
    auto *medium = appBar("appBarMedium", "Medium flexible", &w);
    auto *large = appBar("appBarLarge", "Large flexible", &w);
    large->setProperty("materialSubtitle", "With a subtitle");
    for (QToolBar *bar : {small, subtitled, medium, large}) {
        column(&w)->addWidget(bar);
        auto *line = new QFrame(&w);
        line->setFrameShape(QFrame::HLine);
        column(&w)->addWidget(line);
    }
    fit(&w, 400);
    return picture(w, "app-bars");
}

bool toolBars() {
    auto *w = new QWidget;
    w->resize(420, 330);
    auto *layout = new QVBoxLayout(w);
    layout->setContentsMargins(0, 16, 0, 0);
    layout->setSpacing(16);
    for (const char *kind : {"floating", "floatingVibrant"}) {
        auto *format = new QToolBar(w);
        format->setProperty("materialToolBar", QString::fromLatin1(kind));
        for (const char *name : {"bold", "italic", "underline"})
            format->addAction(icon(name), QString::fromLatin1(name))->setCheckable(true);
        format->actions().first()->setChecked(true);
        format->addSeparator();
        format->addAction(icon("edit"), "Edit");
        format->addAction(icon("share"), "Share");
        layout->addWidget(format, 0, Qt::AlignHCenter);
    }
    layout->addStretch(1);
    auto *docked = new QToolBar(w);
    docked->setProperty("materialToolBar", "docked");
    for (const char *name : {"home", "search", "star", "settings"})
        docked->addAction(icon(name), QString::fromLatin1(name));
    auto *fab = button(QString(), "fab", docked);
    fab->setIcon(icon("plus"));
    docked->addWidget(fab);
    layout->addWidget(docked);
    return picture(*w, "toolbars");
}

bool menus() {
    auto *w = new QWidget;
    w->resize(520, 330);
    auto *plain = new QMenu(w);
    plain->addAction(icon("edit"), "Edit")->setShortcut(QKeySequence("Ctrl+E"));
    QAction *share = plain->addAction(icon("share"), "Share");
    share->setProperty("materialTrailingIcon", icon("chevron"));
    QAction *starred = plain->addAction("Starred");
    starred->setCheckable(true);
    starred->setChecked(true);
    plain->addSeparator();
    plain->addAction("Settings");
    plain->addAction("Disabled")->setEnabled(false);

    auto *grouped = new QMenu(w);
    grouped->setProperty("materialMenu", "grouped");
    grouped->addAction("Cut");
    grouped->addAction("Copy");
    grouped->addAction("Paste");
    grouped->addSeparator();
    grouped->addAction("Select all");
    grouped->addSeparator();
    grouped->addAction("Share\nSend a copy to someone");
    return picture(*w, "menus", nullptr, [=] {
        plain->popup(QPoint(8, 8));
        plain->setActiveAction(share);
        grouped->popup(QPoint(268, 8));
    });
}

bool toolTips() {
    auto *w = new QWidget;
    w->resize(240, 110);
    auto *save = new QPushButton("Save", w);
    save->setProperty("materialButton", "outlined");
    save->move(16, 16);
    save->resize(save->sizeHint());
    return picture(*w, "tooltips", nullptr,
                   [=] { QToolTip::showText(save->mapToGlobal(QPoint(10, save->height())), "Saves the note", save); });
}

bool richToolTip() {
    auto *w = new QWidget;
    w->resize(360, 180);
    auto *info = new QToolButton(w);
    info->setProperty("materialIconButton", "standard");
    info->setIcon(icon("star"));
    info->move(16, 16);
    info->resize(info->sizeHint());
    info->setProperty("materialToolTip", "rich");
    const QString text = "Starred notes\nStarred notes stay at the top of the list, whatever their date.";
    return picture(*w, "tooltip-rich", nullptr,
                   [=] { QToolTip::showText(info->mapToGlobal(QPoint(8, info->height())), text, info); });
}

bool snackbar() {
    auto *window = new QMainWindow;
    window->resize(400, 260);
    auto *content = new QLabel("The content of the window");
    content->setAlignment(Qt::AlignCenter);
    window->setCentralWidget(content);
    auto *bar = new QStatusBar;
    bar->setProperty("materialStatusBar", "snackbar");
    bar->setProperty("materialCloseButton", true);
    bar->addPermanentWidget(new QPushButton("Undo"));
    window->setStatusBar(bar);
    return picture(*window, "snackbar", nullptr, [bar] { bar->showMessage("Note archived"); });
}

bool lists() {
    QWidget &w = *page(720);
    auto *line = new QHBoxLayout;
    line->setSpacing(16);
    column(&w)->addLayout(line);

    auto *list = new QListWidget(&w);
    list->setProperty("materialListAvatars", true);
    list->setProperty("materialListTrailingIcon", icon("chevron"));
    list->addItem(new QListWidgetItem(avatar('A', QColor(0x6a, 0x4c, 0x93)), "Ali Connors"));
    list->addItem(new QListWidgetItem(avatar('S', QColor(0x00, 0x6a, 0x60)),
                                      "Brunch this weekend?\nSandra Adams: I'll be in your neighborhood"));
    list->addItem(new QListWidgetItem(avatar('J', QColor(0xa1, 0x41, 0x2c)),
                                      "Summer BBQ\t15 min\nTo: Alex, Scott, Jennifer\nWish I could come, but I'm "
                                      "out of town this weekend."));
    auto *checked = new QListWidgetItem(avatar('T', QColor(0x38, 0x6a, 0x20)), "Trevor Hansen\nOn the team");
    checked->setFlags(checked->flags() | Qt::ItemIsUserCheckable);
    checked->setCheckState(Qt::Checked);
    list->addItem(checked);
    list->setFixedHeight(330);
    line->addWidget(list, 3);

    auto *segmented = new QListWidget(&w);
    segmented->setProperty("materialList", "segmented");
    segmented->setFrameShape(QFrame::NoFrame);
    segmented->setIconSize(QSize(24, 24));
    int i = 0;
    for (const char *name : {"Wi-Fi\nHome network", "Bluetooth\nOff", "Battery\n80%", "Display\nDark theme"})
        segmented->addItem(new QListWidgetItem(tabIcon(i++), QString::fromLatin1(name)));
    segmented->setCurrentRow(1);
    segmented->setFixedHeight(330);
    line->addWidget(segmented, 2);
    fit(&w, 720);
    return picture(w, "lists");
}

bool datePickers() {
    QWidget &w = *page(10);
    auto *line = new QHBoxLayout;
    line->setSpacing(24);
    column(&w)->addLayout(line);
    for (const char *kind : {"modal", "docked"}) {
        auto *calendar = new QCalendarWidget(&w);
        calendar->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
        calendar->setProperty("materialDatePicker", QString::fromLatin1(kind));
        calendar->setSelectedDate(QDate(2026, 11, 17));
        line->addWidget(calendar, 0, Qt::AlignTop);
    }
    w.resize(w.sizeHint());
    return picture(w, "date-pickers");
}

bool timePickers() {
    QWidget &w = *page(10);
    auto *line = new QHBoxLayout;
    line->setSpacing(24);
    column(&w)->addLayout(line);
    auto *input = new QTimeEdit(QTime(7, 45), &w);
    input->setDisplayFormat("h:mm AP");
    input->setProperty("materialTimeInput", true);
    auto *dial = new QTimeEdit(QTime(7, 45), &w);
    dial->setDisplayFormat("h:mm AP");
    dial->setProperty("materialTimeInput", "dial");
    line->addWidget(input, 0, Qt::AlignTop);
    line->addWidget(dial, 0, Qt::AlignTop);
    w.resize(w.sizeHint());
    return picture(w, "time-pickers");
}

bool sheet(const char *kind, const char *name) {
    auto *window = new QMainWindow;
    window->resize(400, std::string(kind) == "drawer" ? 400 : 420);
    auto *content = new QLabel("The content of the window");
    content->setAlignment(Qt::AlignCenter);
    window->setCentralWidget(content);
    auto *dialog = new QDialog(window);
    dialog->setProperty("materialSheet", QString::fromLatin1(kind));
    auto *layout = new QVBoxLayout(dialog);
    if (std::string(kind) == "drawer") {
        layout->setContentsMargins(0, 16, 0, 16);
        auto *heading = new QLabel("Mail", dialog);
        heading->setContentsMargins(28, 0, 28, 8);
        layout->addWidget(heading);
        auto *list = new QListWidget(dialog);
        list->setProperty("materialList", "navigationDrawer");
        list->setIconSize(QSize(24, 24));
        int i = 0;
        for (const char *dest : {"Home", "Inbox", "Starred", "Settings"})
            list->addItem(new QListWidgetItem(tabIcon(i++), QString::fromLatin1(dest)));
        list->setCurrentRow(1);
        layout->addWidget(list);
    } else {
        layout->setContentsMargins(16, 0, 16, 16);
        auto *list = new QListWidget(dialog);
        list->setFrameShape(QFrame::NoFrame);
        list->setProperty("materialList", "segmented");
        list->setProperty("materialListTrailingIcon", icon("chevron"));
        for (const char *nut :
             {"Acorn\nThe nut of the oak", "Hazelnut\nThe nut of the hazel", "Walnut\nThe nut of the walnut tree"})
            list->addItem(QString::fromLatin1(nut));
        list->setFixedHeight(3 * 74 + 4);
        layout->addWidget(list);
    }
    return picture(*window, name, nullptr,
                   [dialog] {
                       dialog->open();
                       // A picture at rest: no focus ring on the list that opening gave the focus to.
                       if (QWidget *focused = dialog->focusWidget())
                           focused->clearFocus();
                   },
                   {dialog});
}

bool dialogs() {
    auto *window = new QWidget;
    window->resize(420, 300);
    auto *box = new QMessageBox(QMessageBox::NoIcon, "Discard draft?", "Discard draft?",
                                QMessageBox::Discard | QMessageBox::Cancel, window);
    box->setInformativeText("The note has changes that are not saved.");
    return picture(*window, "dialog", nullptr, [box] { box->open(); }, {box});
}

bool groupBoxes() {
    QWidget &w = *page(420, 16);
    auto *line = new QHBoxLayout;
    line->setSpacing(16);
    column(&w)->addLayout(line);
    auto *outlined = new QGroupBox("Notifications", &w);
    auto *inside = new QVBoxLayout(outlined);
    auto *a = new QCheckBox("Sounds", outlined);
    a->setChecked(true);
    inside->addWidget(a);
    inside->addWidget(new QCheckBox("Vibrate", outlined));
    auto *flat = new QGroupBox("Privacy", &w);
    flat->setFlat(true);
    flat->setCheckable(true);
    auto *flatInside = new QVBoxLayout(flat);
    auto *s = new QCheckBox("Share usage data", flat);
    s->setProperty("materialSwitch", true);
    flatInside->addWidget(s);
    flatInside->addStretch(1);
    line->addWidget(outlined, 1);
    line->addWidget(flat, 1);
    fit(&w, 420);
    return picture(w, "group-boxes");
}

// Lets fontconfig see only the families the pictures are drawn with, so that they are the same on every machine.
void restrictFonts() {
    if (std::getenv("FONTCONFIG_FILE"))
        return;
    static const std::string path = "/tmp/render_material_fonts.conf";
    std::FILE *file = std::fopen(path.c_str(), "w");
    if (!file)
        return;
    std::fputs("<?xml version=\"1.0\"?>\n<!DOCTYPE fontconfig SYSTEM \"fonts.dtd\">\n<fontconfig>\n"
               "  <include ignore_missing=\"yes\">/etc/fonts/fonts.conf</include>\n  <selectfont>\n    <acceptfont>\n",
               file);
    for (const char *family : {"Noto Sans", "Noto Sans Mono", "DejaVu Sans", "DejaVu Sans Mono", "Liberation Sans"})
        std::fprintf(file, "      <pattern><patelt name=\"family\"><string>%s</string></patelt></pattern>\n", family);
    std::fputs("    </acceptfont>\n    <rejectfont><pattern/></rejectfont>\n  </selectfont>\n</fontconfig>\n", file);
    std::fclose(file);
    ::setenv("FONTCONFIG_FILE", path.c_str(), 1);
}

} // namespace

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: render_material <directory> [name...]\n");
        return 2;
    }
    ::setenv("QT_QPA_PLATFORM", "offscreen", 1);
    ::setenv("QT_SCALE_FACTOR", "1", 1);
    restrictFonts();
    QApplication app(argc, argv);
    app.styleHints()->setColorScheme(Qt::ColorScheme::Light);
    useStyle();

    g_directory = argv[1];
    ::mkdir(g_directory.c_str(), 0755);
    ::mkdir((g_directory + "/material3").c_str(), 0755);
    struct Picture {
        const char *name;
        std::function<bool()> render;
    };
    const std::vector<Picture> pictures = {
        {"schemes", [] { return schemes(); }},
        {"buttons", [] { return buttons(); }},
        {"button-sizes", [] { return buttonSizes(); }},
        {"button-shapes", [] { return buttonShapes(); }},
        {"fab", [] { return fabs(); }},
        {"fab-menu", [] { return fabMenu(); }},
        {"icon-buttons", [] { return iconButtons(); }},
        {"button-group", [] { return buttonGroup(); }},
        {"split-button", [] { return splitButton(); }},
        {"chips", [] { return chips(); }},
        {"cards", [] { return cards(); }},
        {"text-fields", [] { return textFields(); }},
        {"search-bar", [] { return searchBar(); }},
        {"text-edits", [] { return textEdits(); }},
        {"spin-boxes", [] { return spinBoxes(); }},
        {"combo-box", [] { return comboBoxes(); }},
        {"selection", [] { return selection(); }},
        {"sliders", [] { return sliders(); }},
        {"slider-value", [] { return sliderValue(); }},
        {"progress", [] { return progress(); }},
        {"tabs", [] { return tabs(); }},
        {"navigation-bar", [] { return navigationBar(); }},
        {"navigation-rail", [] { return navigationRail("navigationRail", "navigation-rail"); }},
        {"navigation-rail-expanded",
         [] { return navigationRail("navigationRailExpanded", "navigation-rail-expanded"); }},
        {"app-bars", [] { return appBars(); }},
        {"toolbars", [] { return toolBars(); }},
        {"menus", [] { return menus(); }},
        {"tooltips", [] { return toolTips(); }},
        {"tooltip-rich", [] { return richToolTip(); }},
        {"snackbar", [] { return snackbar(); }},
        {"lists", [] { return lists(); }},
        {"date-pickers", [] { return datePickers(); }},
        {"time-pickers", [] { return timePickers(); }},
        {"sheet-bottom", [] { return sheet("bottom", "sheet-bottom"); }},
        {"sheet-drawer", [] { return sheet("drawer", "sheet-drawer"); }},
        {"dialog", [] { return dialogs(); }},
        {"group-boxes", [] { return groupBoxes(); }},
    };
    bool ok = true;
    for (const auto &[name, render] : pictures) {
        bool wanted = argc == 2;
        for (int i = 2; i < argc; ++i)
            wanted = wanted || std::string(argv[i]) == name;
        if (wanted)
            ok = render() && ok;
    }
    return ok ? 0 : 1;
}
