// MIT License - see LICENSE
/*!
    \page render-styles.html
    \title Rendering NtAdwaita and Fusion
    \brief Renders the widgets of Nt Widgets in the NtAdwaita or the Fusion style to PNG files.

    Renders the widgets of Nt Widgets in the NtAdwaita or the Fusion style to PNG files: the pictures of the
    "NtAdwaita" and "Fusion" pages of the reference documentation. It needs no display, since it paints with
    QWidget::grab() on the offscreen platform, and the pictures do not depend on the machine: the fonts are
    restricted, the scale is 1 and the desktop has no accent, so that NtAdwaita has its blue.

    \badcode
    render_styles <directory> NtAdwaita     writes <directory>/ntadwaita/<name>-light.png and <name>-dark.png
    render_styles <directory> Fusion        writes <directory>/fusion/<name>-light.png and <name>-dark.png
    render_styles <directory> windows11     writes <directory>/windows11/<name>-light.png and <name>-dark.png (and type-*)
    \endcode

    For Fusion the scenes leave out what only NtAdwaita reads (the properties of switches, cards, sidebars and
    search fields), so that its pictures show Qt's own widgets.

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target render_styles
    build/render_styles
    \endcode

    \section1 Classes used

    QApplication, QCalendarWidget, QCheckBox, QComboBox, QCoreApplication, QDate, QDateEdit, QDial,
    QDialogButtonBox, QDoubleSpinBox, QFont, QFormLayout, QFrame, QGridLayout, QGroupBox, QHBoxLayout, QHeaderView,
    QImage, QInputDialog, QKeySequence, QLabel, QLineEdit, QListWidget, QMainWindow, QMenu, QMenuBar, QMessageBox,
    QPoint, QProgressBar, QProgressDialog, QPushButton, QRadioButton, QScrollBar, QSlider, QSpinBox, QStatusBar,
    QString, QStringList, QStyleFactory, QStyleHints, QTabBar, QTabWidget, QTableWidget, QTableWidgetItem,
    QTimeEdit, QToolBar, QToolButton, QToolTip, QTreeWidget, QTreeWidgetItem, QVBoxLayout, QWidget, QWizard,
    QWizardPage.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/widgets/render_styles.cpp}{widgets/render_styles.cpp}
*/
#include <QApplication>
#include <QCalendarWidget>
#include <QCheckBox>
#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDial>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QImage>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QProgressBar>
#include <QProgressDialog>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollBar>
#include <QSlider>
#include <QSpinBox>
#include <QStatusBar>
#include <QStyleFactory>
#include <QStyleHints>
#include <QTabBar>
#include <QTableWidget>
#include <QTabWidget>
#include <QTimeEdit>
#include <QToolBar>
#include <QToolButton>
#include <QToolTip>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <QWizard>

#include <cstdio>
#include <cstdlib>
#include <functional>
#include <memory>
#include <string>
#include <sys/stat.h>

namespace {

bool g_adwaita = false;            // the extras that NtAdwaita and Fluent read are in the scenes
bool g_fluent = false;             // ... but not the ones that only NtAdwaita reads (cards, search fields, sidebars)
std::string g_directory;           // <directory>/<style>
const char *g_scheme = "light";    // "light" or "dark", for the names of the files
bool g_ok = true;

// The fonts that every machine of the project has, so that the pictures are the same everywhere.
void restrictFonts() {
    if (std::getenv("FONTCONFIG_FILE"))
        return;
    static const std::string path = "/tmp/render_styles_fonts.conf";
    std::FILE *file = std::fopen(path.c_str(), "w");
    if (!file)
        return;
    std::fputs("<?xml version=\"1.0\"?>\n<!DOCTYPE fontconfig SYSTEM \"fonts.dtd\">\n<fontconfig>\n"
               "  <include ignore_missing=\"yes\">/etc/fonts/fonts.conf</include>\n  <selectfont>\n    <acceptfont>\n",
               file);
    for (const char *family : {"Noto Sans", "Noto Serif", "Noto Sans Mono", "DejaVu Sans", "DejaVu Serif",
                               "DejaVu Sans Mono", "Liberation Sans", "Liberation Serif", "Liberation Mono"})
        std::fprintf(file, "      <pattern><patelt name=\"family\"><string>%s</string></patelt></pattern>\n", family);
    std::fputs("    </acceptfont>\n    <rejectfont><pattern/></rejectfont>\n  </selectfont>\n</fontconfig>\n", file);
    std::fclose(file);
    ::setenv("FONTCONFIG_FILE", path.c_str(), 1);
}

void settle() {
    for (int i = 0; i < 8; ++i)
        QCoreApplication::processEvents();
}

// Saves the picture of `widget`, which is shown for the purpose, as <name>-<scheme>.png.
void save(QWidget &widget, const char *name) {
    widget.show();
    settle();
    const QImage image = widget.grab().toImage();
    const std::string path = g_directory + "/" + name + "-" + g_scheme + ".png";
    if (image.isNull() || !image.save(QString::fromStdString(path))) {
        std::fprintf(stderr, "render_styles: cannot write %s\n", path.c_str());
        g_ok = false;
        return;
    }
    std::printf("%s %dx%d\n", path.c_str(), image.width(), image.height());
}

// A plain surface of the window color, with a layout, for the controls of a scene.
class Scene : public QWidget {
public:
    explicit Scene(int width = 0) {
        setAutoFillBackground(true);
        if (width > 0)
            setFixedWidth(width);
    }
};

QHBoxLayout *row(QVBoxLayout *column, int spacing = 8) {
    auto *line = new QHBoxLayout;
    line->setSpacing(spacing);
    column->addLayout(line);
    return line;
}

QPushButton *push(const QString &text) { return new QPushButton(text); }

void buttons() {
    Scene scene;
    auto *column = new QVBoxLayout(&scene);
    column->setContentsMargins(16, 16, 16, 16);
    column->setSpacing(12);
    auto *first = row(column);
    auto *isDefault = push("Default");
    isDefault->setDefault(true);
    first->addWidget(isDefault);
    first->addWidget(push("Button"));
    auto *flat = push("Flat");
    flat->setFlat(true);
    first->addWidget(flat);
    auto *disabled = push("Disabled");
    disabled->setEnabled(false);
    first->addWidget(disabled);
    auto *menuButton = push("Menu");
    auto *menu = new QMenu(menuButton);
    menu->addAction("First");
    menuButton->setMenu(menu);
    first->addWidget(menuButton);
    if (g_adwaita) {
        auto *destructive = push("Destructive");
        destructive->setProperty("ntDestructive", true);
        first->addWidget(destructive);
    }
    first->addStretch();
    auto *second = row(column);
    auto *tool = new QToolButton;
    tool->setText("Tool");
    second->addWidget(tool);
    auto *arrow = new QToolButton;
    arrow->setArrowType(Qt::DownArrow);
    second->addWidget(arrow);
    auto *split = new QToolButton;
    split->setText("Split");
    split->setPopupMode(QToolButton::MenuButtonPopup);
    split->setMenu(menu);
    second->addWidget(split);
    auto *checked = push("Checked");
    checked->setCheckable(true);
    checked->setChecked(true);
    second->addWidget(checked);
    second->addStretch();
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    column->addWidget(buttons);
    save(scene, "buttons");
}

void toggles() {
    Scene scene;
    auto *grid = new QGridLayout(&scene);
    grid->setContentsMargins(16, 16, 16, 16);
    grid->setHorizontalSpacing(32);
    grid->setVerticalSpacing(10);
    auto *unchecked = new QCheckBox("Unchecked");
    auto *checked = new QCheckBox("Checked");
    checked->setChecked(true);
    auto *partly = new QCheckBox("Partly checked");
    partly->setTristate(true);
    partly->setCheckState(Qt::PartiallyChecked);
    auto *off = new QCheckBox("Disabled");
    off->setEnabled(false);
    auto *first = new QRadioButton("First choice");
    first->setChecked(true);
    auto *second = new QRadioButton("Second choice");
    auto *offRadio = new QRadioButton("Disabled");
    offRadio->setEnabled(false);
    for (QWidget *w : {static_cast<QWidget *>(unchecked), static_cast<QWidget *>(checked),
                       static_cast<QWidget *>(partly), static_cast<QWidget *>(off)})
        grid->addWidget(w, grid->rowCount(), 0);
    int line = 0;
    for (QWidget *w : {static_cast<QWidget *>(first), static_cast<QWidget *>(second),
                       static_cast<QWidget *>(offRadio)})
        grid->addWidget(w, line++, 1);
    if (g_adwaita) {
        auto *on = new QCheckBox("Switch, on");
        on->setProperty("materialSwitch", true);
        on->setChecked(true);
        auto *rest = new QCheckBox("Switch, off");
        rest->setProperty("materialSwitch", true);
        auto *none = new QCheckBox("Disabled");
        none->setProperty("materialSwitch", true);
        none->setEnabled(false);
        line = 0;
        for (QWidget *w : {static_cast<QWidget *>(on), static_cast<QWidget *>(rest), static_cast<QWidget *>(none)})
            grid->addWidget(w, line++, 2);
    }
    save(scene, "toggles");
}

void fields() {
    Scene scene(420);
    auto *form = new QFormLayout(&scene);
    form->setContentsMargins(16, 16, 16, 16);
    form->setVerticalSpacing(10);
    form->addRow("Text", new QLineEdit("Hello, Nt"));
    auto *placeholder = new QLineEdit;
    placeholder->setPlaceholderText("Placeholder text");
    form->addRow("Placeholder", placeholder);
    auto *password = new QLineEdit("secret");
    password->setEchoMode(QLineEdit::Password);
    form->addRow("Password", password);
    auto *clear = new QLineEdit("With a clear button");
    clear->setClearButtonEnabled(true);
    form->addRow("Clear", clear);
    if (g_adwaita) {
        auto *search = new QLineEdit;
        search->setProperty("materialTextField", "search");
        search->setPlaceholderText("Search");
        form->addRow("Search", search);
        auto *error = new QLineEdit("Not a number");
        error->setProperty("materialError", true);
        form->addRow("Error", error);
    }
    auto *disabled = new QLineEdit("Disabled");
    disabled->setEnabled(false);
    form->addRow("Disabled", disabled);
    auto *combo = new QComboBox;
    combo->addItems({"Automatic", "Manual", "Off"});
    form->addRow("Combo box", combo);
    auto *editable = new QComboBox;
    editable->setEditable(true);
    editable->addItems({"Editable", "Another"});
    form->addRow("Editable", editable);
    auto *spin = new QSpinBox;
    spin->setSuffix(" px");
    spin->setValue(42);
    form->addRow("Spin box", spin);
    auto *date = new QDateEdit(QDate(2026, 12, 2));
    form->addRow("Date", date);
    save(scene, "fields");
}

void ranges() {
    Scene scene(440);
    auto *column = new QVBoxLayout(&scene);
    column->setContentsMargins(16, 16, 16, 16);
    column->setSpacing(14);
    auto *slider = new QSlider(Qt::Horizontal);
    slider->setValue(40);
    column->addWidget(slider);
    auto *ticks = new QSlider(Qt::Horizontal);
    ticks->setTickPosition(QSlider::TicksBelow);
    ticks->setTickInterval(10);
    ticks->setValue(70);
    column->addWidget(ticks);
    auto *progress = new QProgressBar;
    progress->setValue(65);
    column->addWidget(progress);
    auto *busy = new QProgressBar;
    busy->setRange(0, 0);
    column->addWidget(busy);
    auto *scroll = new QScrollBar(Qt::Horizontal);
    scroll->setPageStep(30);
    scroll->setValue(20);
    column->addWidget(scroll);
    auto *lower = row(column, 24);
    auto *vertical = new QSlider(Qt::Vertical);
    vertical->setMinimumHeight(90);
    vertical->setValue(60);
    lower->addWidget(vertical);
    auto *dial = new QDial;
    dial->setNotchesVisible(true);
    dial->setValue(35);
    dial->setFixedSize(90, 90);
    lower->addWidget(dial);
    auto *down = new QProgressBar;
    down->setOrientation(Qt::Vertical);
    down->setValue(45);
    down->setMinimumHeight(90);
    lower->addWidget(down);
    lower->addStretch();
    save(scene, "ranges");
}

void tabs() {
    Scene scene;
    auto *column = new QVBoxLayout(&scene);
    column->setContentsMargins(16, 16, 16, 16);
    auto *widget = new QTabWidget;
    for (const char *title : {"Overview", "Network", "Storage"}) {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        layout->addWidget(new QLabel(QString("The page %1.").arg(title)));
        layout->addWidget(new QCheckBox("An option on it"));
        layout->addStretch();
        widget->addTab(page, title);
    }
    widget->setTabsClosable(true);
    widget->setFixedSize(380, 150);
    column->addWidget(widget);
    save(scene, "tabs");
}

void containers() {
    Scene scene(440);
    auto *column = new QVBoxLayout(&scene);
    column->setContentsMargins(16, 16, 16, 16);
    column->setSpacing(12);
    auto *box = new QGroupBox("A group box");
    auto *boxLayout = new QVBoxLayout(box);
    boxLayout->addWidget(new QCheckBox("Inside the group"));
    boxLayout->addWidget(new QRadioButton("Or a choice"));
    column->addWidget(box);
    auto *checkable = new QGroupBox("Checkable");
    checkable->setCheckable(true);
    auto *checkableLayout = new QVBoxLayout(checkable);
    checkableLayout->addWidget(new QLabel("Unchecking disables what is inside."));
    column->addWidget(checkable);
    if (g_adwaita && !g_fluent) {
        auto *card = new QFrame;
        card->setProperty("materialCard", "outlined");
        auto *cardLayout = new QVBoxLayout(card);
        cardLayout->addWidget(new QLabel("A card"));
        auto *line = new QFrame;
        line->setFrameShape(QFrame::HLine);
        cardLayout->addWidget(line);
        auto *wake = new QCheckBox("Wake on LAN");
        wake->setProperty("materialSwitch", true);
        cardLayout->addWidget(wake);
        column->addWidget(card);
    } else {
        auto *frame = new QFrame;
        frame->setFrameStyle(static_cast<int>(QFrame::StyledPanel) | static_cast<int>(QFrame::Sunken));
        (new QVBoxLayout(frame))->addWidget(new QLabel("A QFrame with a styled panel"));
        column->addWidget(frame);
    }
    save(scene, "containers");
}

void lists() {
    Scene scene;
    auto *line = new QHBoxLayout(&scene);
    line->setContentsMargins(16, 16, 16, 16);
    line->setSpacing(16);
    auto *list = new QListWidget;
    list->setAlternatingRowColors(true);
    for (const char *name : {"Acorn", "Hazel", "Walnut", "Pecan", "Almond"})
        list->addItem(name);
    list->setCurrentRow(1);
    list->setFixedSize(150, 190);
    line->addWidget(list);
    auto *side = new QVBoxLayout;
    if (g_adwaita && !g_fluent) {
        auto *search = new QLineEdit;
        search->setProperty("materialTextField", "search");
        search->setPlaceholderText("Search");
        side->addWidget(search);
    }
    auto *sidebar = new QListWidget;
    if (g_adwaita && !g_fluent)
        sidebar->setProperty("materialList", "navigationDrawer");
    sidebar->addItems({"Overview", "Network", "Video streams", "Audio", "Storage"});
    sidebar->setCurrentRow(1);
    sidebar->setFixedSize(180, 190);
    side->addWidget(sidebar);
    line->addLayout(side);
    save(scene, "lists");
}

void tables() {
    Scene scene;
    auto *line = new QHBoxLayout(&scene);
    line->setContentsMargins(16, 16, 16, 16);
    line->setSpacing(16);
    auto *tree = new QTreeWidget;
    tree->setHeaderLabels({"Name", "Kind"});
    for (const char *group : {"Fruit", "Nuts"}) {
        auto *top = new QTreeWidgetItem(tree, QStringList{group, "Group"});
        for (const char *child : {"First", "Second"})
            new QTreeWidgetItem(top, QStringList{child, "Item"});
        top->setExpanded(true);
    }
    tree->setCurrentItem(tree->topLevelItem(0));
    tree->setFixedSize(230, 170);
    line->addWidget(tree);
    auto *table = new QTableWidget(4, 3);
    table->setHorizontalHeaderLabels({"One", "Two", "Three"});
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 3; ++c)
            table->setItem(r, c, new QTableWidgetItem(QString("%1, %2").arg(r + 1).arg(c + 1)));
    table->setCurrentCell(1, 1);
    table->setFixedSize(300, 170);
    line->addWidget(table);
    save(scene, "tables");
}

void menus() {
    Scene scene;
    scene.setFixedSize(330, 250);
    auto *bar = new QMenuBar(&scene);
    bar->addMenu("File");
    bar->addMenu("Edit");
    bar->addMenu("View");
    bar->setGeometry(0, 0, 330, bar->sizeHint().height());
    auto *menu = new QMenu(&scene);
    auto *open = menu->addAction("Open...");
    open->setShortcut(QKeySequence("Ctrl+O"));
    menu->addAction("Open recent");
    menu->addSeparator();
    auto *checked = menu->addAction("A checked item");
    checked->setCheckable(true);
    checked->setChecked(true);
    menu->addMenu("A submenu")->addAction("Inside");
    menu->addAction("Quit")->setShortcut(QKeySequence("Ctrl+Q"));
    scene.show();
    settle();
    menu->popup(scene.mapToGlobal(QPoint(16, 40)));
    settle();
    menu->setActiveAction(open);
    save(scene, "menus");
}

void toolTips() {
    Scene scene;
    scene.setFixedSize(300, 120);
    auto *button = push("Rest the mouse here");
    button->setParent(&scene);
    button->move(20, 20);
    button->resize(button->sizeHint());
    button->show();
    scene.show();
    settle();
    QToolTip::showText(button->mapToGlobal(QPoint(40, button->height())), "This is a tool tip", button);
    settle();
    save(scene, "tooltips");
    QToolTip::hideText();
}

void dialogs() {
    {
        QMessageBox box(QMessageBox::Question, "Save changes?", "Do you want to save the changes?",
                        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        box.setInformativeText("Your changes will be lost if you do not save them.");
        box.setDefaultButton(QMessageBox::Save);
        save(box, "message-box");
    }
    {
        QInputDialog dialog;
        dialog.setLabelText("Your name:");
        dialog.setTextValue("Ada");
        save(dialog, "input-dialog");
    }
    {
        QProgressDialog dialog("Copying files...", "Cancel", 0, 100);
        dialog.setMinimumDuration(0);
        dialog.setValue(40);
        save(dialog, "progress-dialog");
    }
    {
        QWizard wizard;
        wizard.setWindowTitle("Setup");
        for (const char *title : {"Welcome", "Settings", "Finish"}) {
            auto *page = new QWizardPage;
            page->setTitle(title);
            page->setSubTitle("A page of a wizard.");
            auto *layout = new QVBoxLayout(page);
            layout->addWidget(new QLabel("Some text on the page."));
            layout->addWidget(new QLineEdit);
            wizard.addPage(page);
        }
        save(wizard, "wizard");
    }
}

// An application window: a side bar, a header, cards of settings and the buttons below them.
void window() {
    QMainWindow main;
    main.setWindowTitle("Device Console");
    main.resize(760, 520);
    auto *bar = main.menuBar();
    bar->addMenu("File");
    bar->addMenu("View");
    bar->addMenu("Help");
    main.statusBar()->showMessage("eth0 linked, 1 Gbps");

    auto *central = new QWidget;
    auto *line = new QHBoxLayout(central);
    line->setContentsMargins(0, 0, 0, 0);
    line->setSpacing(0);
    auto *side = new QVBoxLayout;
    side->setContentsMargins(0, 0, 0, 0);
    side->setSpacing(0);
    if (g_adwaita && !g_fluent) {
        auto *search = new QLineEdit;
        search->setProperty("materialTextField", "search");
        search->setPlaceholderText("Search");
        search->setContentsMargins(8, 8, 8, 8);
        side->addWidget(search);
    }
    auto *sidebar = new QListWidget;
    if (g_adwaita && !g_fluent)
        sidebar->setProperty("materialList", "navigationDrawer");
    sidebar->addItems({"Overview", "Network", "Video streams", "Audio", "Storage", "Settings"});
    sidebar->setCurrentRow(1);
    sidebar->setFixedWidth(200);
    side->addWidget(sidebar);
    line->addLayout(side);

    auto *content = new QVBoxLayout;
    content->setContentsMargins(20, 16, 20, 16);
    content->setSpacing(12);
    auto *header = new QLabel("Interface eth0");
    QFont big = header->font();
    big.setPointSizeF(big.pointSizeF() * 1.5);
    big.setBold(true);
    header->setFont(big);
    content->addWidget(header);
    QFrame *card = new QFrame;
    if (g_adwaita && !g_fluent)
        card->setProperty("materialCard", "outlined");
    else
        card->setFrameStyle(static_cast<int>(QFrame::StyledPanel) | static_cast<int>(QFrame::Sunken));
    auto *form = new QFormLayout(card);
    form->setVerticalSpacing(10);
    auto *enable = new QCheckBox;
    if (g_adwaita)
        enable->setProperty("materialSwitch", true);
    enable->setChecked(true);
    form->addRow("Enable interface", enable);
    auto *addressing = new QComboBox;
    addressing->addItems({"DHCP", "Static", "Link-local"});
    form->addRow("Addressing", addressing);
    form->addRow("Hostname", new QLineEdit("node-01"));
    auto *mtu = new QSpinBox;
    mtu->setRange(576, 9000);
    mtu->setValue(1500);
    form->addRow("MTU", mtu);
    auto *limit = new QSlider(Qt::Horizontal);
    limit->setValue(60);
    form->addRow("Bandwidth limit", limit);
    auto *wake = new QCheckBox;
    wake->setChecked(true);
    form->addRow("Wake on LAN", wake);
    content->addWidget(card);
    auto *usage = new QProgressBar;
    usage->setValue(74);
    content->addWidget(usage);
    content->addStretch();
    auto *buttons = new QHBoxLayout;
    auto *disconnect = push("Disconnect");
    if (g_adwaita)
        disconnect->setProperty("ntDestructive", true);
    buttons->addWidget(disconnect);
    buttons->addStretch();
    buttons->addWidget(push("Reset"));
    auto *apply = push("Apply changes");
    apply->setDefault(true);
    buttons->addWidget(apply);
    content->addLayout(buttons);
    line->addLayout(content, 1);
    main.setCentralWidget(central);
    // The first field to take the focus shows a text cursor and a ring: the list of the side bar does.
    sidebar->setFocus();
    save(main, "window");
}

// The type ramp of the Fluent style: a label for each role, which asks for it with the property fluentText.
void typeRamp() {
    Scene scene(420);
    auto *column = new QVBoxLayout(&scene);
    column->setContentsMargins(16, 16, 16, 16);
    column->setSpacing(6);
    const struct {
        const char *role, *text;
    } roles[] = {{"display", "Display"},       {"titleLarge", "Title large"}, {"title", "Title"},
                 {"subtitle", "Subtitle"},     {"bodyStrong", "Body strong"}, {"body", "Body"},
                 {"caption", "Caption"}};
    for (const auto &r : roles) {
        auto *label = new QLabel(QString::fromLatin1(r.text));
        label->setProperty("fluentText", QString::fromLatin1(r.role));
        column->addWidget(label);
    }
    save(scene, "type");
}

// The navigation and the bars of the Fluent style: the top navigation as a QTabBar, a command bar as a QToolBar, an
// InfoBar of each severity as a QFrame, and a navigation pane as a QListWidget, which ask for them with properties.
void bars() {
    Scene scene(460);
    auto *column = new QVBoxLayout(&scene);
    column->setContentsMargins(16, 16, 16, 16);
    column->setSpacing(10);
    auto *tabs = new QTabBar;
    for (const char *name : {"Home", "Devices", "Settings"})
        tabs->addTab(QString::fromLatin1(name));
    tabs->setProperty("materialTabBar", "navigationBar");
    column->addWidget(tabs);
    auto *commands = new QToolBar;
    commands->setProperty("materialToolBar", "appBar");
    commands->addAction("New");
    commands->addAction("Save");
    commands->addSeparator();
    commands->addAction("Delete");
    column->addWidget(commands);
    const struct {
        const char *kind, *text;
    } infos[] = {{"informational", "A new version is available."},
                 {"success", "The settings were saved."},
                 {"warning", "The battery is low."},
                 {"error", "The connection was lost."}};
    for (const auto &info : infos) {
        auto *frame = new QFrame;
        frame->setProperty("fluentInfoBar", QString::fromLatin1(info.kind));
        auto *inside = new QHBoxLayout(frame);
        inside->addWidget(new QLabel(QString::fromLatin1(info.text)));
        column->addWidget(frame);
    }
    auto *pane = new QListWidget;
    pane->setProperty("materialList", "navigationDrawer");
    pane->addItems({"Overview", "Network", "Video streams", "Audio"});
    pane->setCurrentRow(1);
    pane->setFixedHeight(180);
    column->addWidget(pane);
    save(scene, "bars");
}

// The calendar of the Fluent style. A fixed month in the past, so that the picture does not change with the date (today
// is ringed in the accent, which this month has none of).
void calendar() {
    Scene scene;
    auto *column = new QVBoxLayout(&scene);
    column->setContentsMargins(16, 16, 16, 16);
    auto *calendar = new QCalendarWidget;
    calendar->setSelectedDate(QDate(2024, 3, 14));
    calendar->setCurrentPage(2024, 3);
    calendar->setGridVisible(false);
    column->addWidget(calendar);
    save(scene, "calendar");
}

} // namespace

int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::fprintf(stderr, "usage: render_styles <directory> <NtAdwaita|Fusion|windows11>\n");
        return 2;
    }
    // The pictures do not depend on the machine: no display, no desktop, sizes in units of one pixel.
    ::setenv("QT_QPA_PLATFORM", "offscreen", 1);
    ::setenv("QT_SCALE_FACTOR", "1", 1);
    ::unsetenv("QT_STYLE_OVERRIDE");
    restrictFonts();
    QApplication app(argc, argv);
    const std::string style = argv[2];
    if (!QApplication::setStyle(QString::fromStdString(style))) {
        std::fprintf(stderr, "render_styles: there is no style %s\n", style.c_str());
        return 2;
    }
    g_fluent = style == "windows11";
    g_adwaita = style == "NtAdwaita" || g_fluent;
    std::string key = style;
    for (char &c : key)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    ::mkdir(argv[1], 0755);
    g_directory = std::string(argv[1]) + "/" + key;
    ::mkdir(g_directory.c_str(), 0755);

    for (const Qt::ColorScheme scheme : {Qt::ColorScheme::Light, Qt::ColorScheme::Dark}) {
        g_scheme = scheme == Qt::ColorScheme::Light ? "light" : "dark";
        app.styleHints()->setColorScheme(scheme);
        for (void (*scene)() : {buttons, toggles, fields, ranges, tabs, containers, lists, tables, menus, toolTips,
                                dialogs, window})
            scene();
        if (g_fluent) {
            typeRamp();
            bars();
            calendar();
        }
    }
    return g_ok ? 0 : 1;
}
