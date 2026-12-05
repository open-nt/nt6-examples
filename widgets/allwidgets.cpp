// MIT License - see LICENSE
/*!
    \page allwidgets.html
    \title All Widgets
    \brief Every widget of Nt Widgets in one window, a tab for each group, with a choice of the style and the color scheme.

    Every widget of Nt Widgets in one window, a tab for each group, with a choice of the style and the color scheme.

    \badcode
    allwidgets                       run it
    allwidgets --style Material3     start in a style
    allwidgets --dark                start dark
    allwidgets --shots <directory>   save a picture of each tab and quit
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target allwidgets
    build/allwidgets
    \endcode

    \section1 Classes used

    QAction, QApplication, QBrush, QCalendarWidget, QCheckBox, QColor, QColorDialog, QColumnView, QComboBox,
    QCommandLinkButton, QCompleter, QCoreApplication, QDate, QDateEdit, QDateTime, QDateTimeEdit, QDial,
    QDialogButtonBox, QDir, QDockWidget, QDoubleSpinBox, QErrorMessage, QFileDialog, QFocusFrame, QFontComboBox,
    QFontDialog, QFrame, QGraphicsScene, QGraphicsView, QGridLayout, QGroupBox, QGuiApplication, QHBoxLayout,
    QHeaderView, QInputDialog, QKeySequence, QKeySequenceEdit, QLCDNumber, QLabel, QLineEdit, QListWidget,
    QListWidgetItem, QMainWindow, QMdiArea, QMdiSubWindow, QMenu, QMessageBox, QObject, QPainter, QPen, QPixmap,
    QPlainTextEdit, QProgressBar, QProgressDialog, QPushButton, QRadioButton, QRubberBand, QScrollArea, QScrollBar,
    QSizeGrip, QSlider, QSpinBox, QSplashScreen, QSplitter, QStackedWidget, QStandardItem, QStandardItemModel,
    QStatusBar, QString, QStringList, QStyle, QStyleFactory, QSystemTrayIcon, QTabWidget, QTableWidget,
    QTableWidgetItem, QTextBrowser, QTextEdit, QTime, QTimeEdit, QTimer, QToolBar, QToolBox, QToolButton, QToolTip,
    QTreeView, QUndoCommand, QUndoStack, QUndoView, QVBoxLayout, QWhatsThis, QWidget, QWizard, QWizardPage.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/widgets/allwidgets.cpp}{widgets/allwidgets.cpp}
*/
#include <QtGui/QtGui>
#include <QtWidgets/QtWidgets>

#include <cstdio>

namespace {

// A titled box with its widgets in a column.
QGroupBox *box(const QString &title, std::initializer_list<QWidget *> widgets, bool stretch = true) {
    auto *group = new QGroupBox(title);
    auto *layout = new QVBoxLayout(group);
    for (QWidget *w : widgets)
        layout->addWidget(w);
    if (stretch)
        layout->addStretch();
    return group;
}

QWidget *row(std::initializer_list<QWidget *> widgets) {
    auto *holder = new QWidget;
    auto *layout = new QHBoxLayout(holder);
    layout->setContentsMargins(0, 0, 0, 0);
    for (QWidget *w : widgets)
        layout->addWidget(w);
    layout->addStretch();
    return holder;
}

// Boxes side by side.
QWidget *columns(std::initializer_list<QWidget *> widgets) {
    auto *page = new QWidget;
    auto *layout = new QHBoxLayout(page);
    for (QWidget *w : widgets)
        layout->addWidget(w, 1);
    return page;
}

QPushButton *push(const QString &text) { return new QPushButton(text); }

QWidget *buttonsPage() {
    auto *plain = push("Push button");
    auto *isDefault = push("Default button");
    isDefault->setDefault(true);
    auto *checkable = push("Checked button");
    checkable->setCheckable(true);
    checkable->setChecked(true);
    auto *flat = push("Flat button");
    flat->setFlat(true);
    auto *disabled = push("Disabled");
    disabled->setEnabled(false);
    auto *withMenu = push("With a menu");
    auto *menu = new QMenu(withMenu);
    menu->addAction("First");
    menu->addAction("Second");
    withMenu->setMenu(menu);

    auto *tool = new QToolButton;
    tool->setText("Tool");
    auto *arrow = new QToolButton;
    arrow->setArrowType(Qt::DownArrow);
    auto *split = new QToolButton;
    split->setText("Split");
    split->setPopupMode(QToolButton::MenuButtonPopup);
    split->setMenu(menu);
    auto *raised = new QToolButton;
    raised->setText("Auto raise");
    raised->setAutoRaise(true);
    auto *link = new QCommandLinkButton("Command link button", "With a line that says what it does");

    // NtAdwaita and Material3 draw these their own way; other styles show an ordinary button and check boxes.
    auto *destructive = push("Destructive button");
    destructive->setProperty("ntDestructive", true);
    auto *switchOn = new QCheckBox("Switch, on");
    switchOn->setProperty("materialSwitch", true);
    switchOn->setChecked(true);
    auto *switchOff = new QCheckBox("Switch, off");
    switchOff->setProperty("materialSwitch", true);

    auto *dialogButtons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel |
                                               QDialogButtonBox::Apply | QDialogButtonBox::Help);

    auto *checked = new QCheckBox("Checked");
    checked->setChecked(true);
    auto *partly = new QCheckBox("Partly checked");
    partly->setTristate(true);
    partly->setCheckState(Qt::PartiallyChecked);
    auto *off = new QCheckBox("Disabled");
    off->setEnabled(false);
    auto *first = new QRadioButton("First choice");
    first->setChecked(true);
    auto *offRadio = new QRadioButton("Disabled");
    offRadio->setEnabled(false);

    return columns({box("QPushButton", {plain, isDefault, destructive, checkable, flat, disabled, withMenu}),
                    box("QToolButton, QCommandLinkButton, QDialogButtonBox",
                        {row({tool, arrow, split, raised}), link, dialogButtons}),
                    box("QCheckBox and QRadioButton", {new QCheckBox("Unchecked"), checked, partly, off, first,
                                                       new QRadioButton("Second choice"), offRadio, switchOn, switchOff})});
}

QWidget *inputPage() {
    auto *placeholder = new QLineEdit;
    placeholder->setPlaceholderText("Placeholder text");
    auto *clearable = new QLineEdit("With a clear button");
    clearable->setClearButtonEnabled(true);
    auto *password = new QLineEdit("secret");
    password->setEchoMode(QLineEdit::Password);
    auto *completed = new QLineEdit;
    completed->setPlaceholderText("Completer: type a month");
    completed->setCompleter(new QCompleter({"January", "February", "March", "April", "May", "June"}, completed));
    auto *readOnly = new QLineEdit("Read only");
    readOnly->setReadOnly(true);
    auto *disabled = new QLineEdit("Disabled");
    disabled->setEnabled(false);
    auto *keys = new QKeySequenceEdit(QKeySequence("Ctrl+Shift+N"));

    auto *combo = new QComboBox;
    combo->addItems({"Combo box", "Second item", "Third item"});
    auto *editable = new QComboBox;
    editable->setEditable(true);
    editable->addItems({"Editable combo box", "Another"});
    auto *spin = new QSpinBox;
    spin->setSuffix(" px");
    spin->setValue(42);
    auto *real = new QDoubleSpinBox;
    real->setPrefix("x ");
    real->setValue(1.25);
    const QDateTime when(QDate(2026, 12, 1), QTime(9, 30));
    auto *date = new QDateEdit(when.date());
    date->setCalendarPopup(true);

    auto *plainText = new QPlainTextEdit("QPlainTextEdit\nholds plain text,\nline by line.");
    auto *rich = new QTextEdit;
    rich->setHtml("<h3>QTextEdit</h3><p><b>Bold</b>, <i>italic</i> and <u>underlined</u> text.</p>"
                  "<ul><li>One</li><li>Two</li></ul>");
    auto *browser = new QTextBrowser;
    browser->setHtml("<h3>QTextBrowser</h3><p>Shows rich text with <a href=\"#there\">a link</a>.</p>");

    return columns({box("Lines", {placeholder, clearable, password, completed, readOnly, disabled, keys}),
                    box("Choices, numbers and dates",
                        {combo, editable, new QFontComboBox, spin, real, date, new QTimeEdit(when.time()),
                         new QDateTimeEdit(when)}),
                    box("Text", {plainText, rich, browser}, false)});
}

QWidget *rangesPage() {
    auto *slider = new QSlider(Qt::Horizontal);
    slider->setValue(40);
    auto *ticks = new QSlider(Qt::Horizontal);
    ticks->setTickPosition(QSlider::TicksBelow);
    ticks->setTickInterval(10);
    ticks->setValue(70);
    auto *upright = new QSlider(Qt::Vertical);
    upright->setValue(60);
    upright->setMinimumHeight(150);
    auto *scroll = new QScrollBar(Qt::Horizontal);
    scroll->setPageStep(30);
    auto *scrollUpright = new QScrollBar(Qt::Vertical);
    scrollUpright->setPageStep(30);
    auto *dial = new QDial;
    dial->setNotchesVisible(true);
    dial->setValue(35);
    dial->setMinimumSize(120, 120);
    auto *progress = new QProgressBar;
    progress->setValue(65);
    auto *busy = new QProgressBar;
    busy->setRange(0, 0);
    auto *level = new QProgressBar;
    level->setOrientation(Qt::Vertical);
    level->setValue(45);
    level->setMinimumHeight(150);
    auto *lcd = new QLCDNumber(5);
    lcd->display(12345);
    lcd->setMinimumHeight(60);
    QObject::connect(slider, &QSlider::valueChanged, progress, &QProgressBar::setValue);

    return columns({box("QSlider and QScrollBar", {slider, ticks, scroll, row({upright, scrollUpright})}),
                    box("QDial and QLCDNumber", {dial, lcd}), box("QProgressBar", {progress, busy, level})});
}

QStandardItemModel *treeModel(QObject *parent) {
    auto *model = new QStandardItemModel(parent);
    model->setHorizontalHeaderLabels({"Name", "Kind"});
    for (const char *name : {"Fruit", "Nuts"}) {
        auto *top = new QStandardItem(name);
        for (const char *child : {"First", "Second", "Third"})
            top->appendRow({new QStandardItem(child), new QStandardItem("Item")});
        model->appendRow({top, new QStandardItem("Group")});
    }
    return model;
}

QWidget *viewsPage() {
    auto *list = new QListWidget;
    list->setAlternatingRowColors(true);
    for (const char *name : {"Acorn", "Hazel", "Walnut", "Pecan", "Almond"}) {
        auto *item = new QListWidgetItem(name, list);
        item->setCheckState(list->count() % 2 ? Qt::Checked : Qt::Unchecked);
    }
    list->setCurrentRow(1);

    auto *tree = new QTreeView;
    tree->setModel(treeModel(tree));
    tree->expandAll();

    auto *table = new QTableWidget(4, 3);
    table->setHorizontalHeaderLabels({"One", "Two", "Three"});
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 3; ++c)
            table->setItem(r, c, new QTableWidgetItem(QString("%1, %2").arg(r + 1).arg(c + 1)));
    table->horizontalHeader()->setStretchLastSection(true);
    table->selectRow(1);

    auto *columnView = new QColumnView;
    columnView->setModel(treeModel(columnView));
    columnView->setCurrentIndex(columnView->model()->index(0, 0));

    auto *undo = new QUndoStack(list);
    undo->push(new QUndoCommand("Add a nut"));
    undo->push(new QUndoCommand("Rename the nut"));
    undo->push(new QUndoCommand("Remove the nut"));

    auto *calendar = new QCalendarWidget;
    calendar->setSelectedDate(QDate(2026, 12, 1));

    auto *page = new QWidget;
    auto *grid = new QGridLayout(page);
    grid->addWidget(box("QListWidget", {list}, false), 0, 0);
    grid->addWidget(box("QTreeView and QHeaderView", {tree}, false), 0, 1);
    grid->addWidget(box("QTableWidget", {table}, false), 0, 2);
    grid->addWidget(box("QColumnView", {columnView}, false), 1, 0, 1, 2);
    grid->addWidget(box("QCalendarWidget", {calendar}, false), 1, 2);
    grid->addWidget(box("QUndoView", {new QUndoView(undo)}, false), 0, 3, 2, 1);
    return page;
}

QWidget *containersPage() {
    auto *tabs = new QTabWidget;
    tabs->setTabsClosable(true);
    tabs->setMovable(true);
    tabs->addTab(new QLabel("The first page"), "First");
    tabs->addTab(new QLabel("The second page"), "Second");
    tabs->addTab(new QLabel("The third page"), "Third");

    auto *toolBox = new QToolBox;
    toolBox->addItem(new QLabel("QToolBox shows one page at a time."), "Drawer one");
    toolBox->addItem(new QLabel("The second drawer."), "Drawer two");
    toolBox->addItem(new QLabel("The third drawer."), "Drawer three");

    auto *stack = new QStackedWidget;
    for (const char *text : {"QStackedWidget, page 1", "QStackedWidget, page 2"})
        stack->addWidget(new QLabel(text));
    auto *next = push("Next page");
    QObject::connect(next, &QPushButton::clicked, stack,
                     [stack] { stack->setCurrentIndex((stack->currentIndex() + 1) % stack->count()); });

    auto *splitter = new QSplitter;
    for (const char *text : {"Left", "Right"}) {
        auto *pane = new QLabel(text);
        pane->setAlignment(Qt::AlignCenter);
        pane->setFrameShape(QFrame::StyledPanel);
        pane->setMinimumHeight(70);
        splitter->addWidget(pane);
    }

    auto *tall = new QWidget;
    auto *tallLayout = new QVBoxLayout(tall);
    for (int i = 1; i <= 15; ++i)
        tallLayout->addWidget(new QLabel(QString("Line %1 of a scroll area").arg(i)));
    auto *area = new QScrollArea;
    area->setWidget(tall);

    auto *checkable = new QGroupBox("Checkable QGroupBox");
    checkable->setCheckable(true);
    (new QVBoxLayout(checkable))->addWidget(new QCheckBox("Inside it"));

    auto *panel = new QFrame;
    panel->setFrameStyle(static_cast<int>(QFrame::Panel) | static_cast<int>(QFrame::Sunken));
    (new QVBoxLayout(panel))->addWidget(new QLabel("QFrame, sunken panel"));
    auto *line = new QFrame;
    line->setFrameShape(QFrame::HLine);

    // A card and a sidebar, which NtAdwaita and Material3 draw their own way.
    auto *card = new QFrame;
    card->setProperty("materialCard", "outlined");
    auto *cardLayout = new QVBoxLayout(card);
    cardLayout->addWidget(new QLabel("A card of rows"));
    auto *divide = new QFrame;
    divide->setFrameShape(QFrame::HLine);
    cardLayout->addWidget(divide);
    auto *wake = new QCheckBox("Wake on LAN");
    wake->setProperty("materialSwitch", true);
    cardLayout->addWidget(wake);
    auto *sidebar = new QListWidget;
    sidebar->setProperty("materialList", "navigationDrawer");
    sidebar->addItems({"Overview", "Network", "Video streams", "Audio", "Storage", "Settings"});
    sidebar->setCurrentRow(1);
    auto *search = new QLineEdit;
    search->setProperty("materialTextField", "search");
    search->setPlaceholderText("Search");

    return columns({box("Tabs and drawers", {tabs, toolBox}, false),
                    box("Stack, splitter and scroll area", {stack, next, splitter, area}, false),
                    box("Boxes and frames", {checkable, panel, line, new QLabel("QLabel under a line"), card, search, sidebar})});
}

QWidget *windowsPage() {
    auto *mdi = new QMdiArea;
    for (const char *title : {"Document one", "Document two"}) {
        auto *text = new QPlainTextEdit(QString("A window of a QMdiArea: %1").arg(title));
        QMdiSubWindow *sub = mdi->addSubWindow(text);
        sub->setWindowTitle(title);
        sub->resize(320, 180);
        sub->move(20 + 200 * (mdi->subWindowList().size() - 1), 20 + 40 * (mdi->subWindowList().size() - 1));
    }

    auto *scene = new QGraphicsScene(mdi);
    scene->addRect(0, 0, 120, 70, QPen(Qt::darkBlue), QBrush(QColor(90, 139, 219)));
    scene->addEllipse(90, 40, 100, 80, QPen(Qt::darkGreen), QBrush(QColor(80, 180, 110, 180)));
    scene->addText("QGraphicsView")->setPos(20, 125);
    auto *view = new QGraphicsView(scene);
    view->setRenderHint(QPainter::Antialiasing);

    auto *inner = new QMainWindow;
    inner->setWindowFlags(Qt::Widget);
    inner->menuBar()->addMenu("File")->addAction("Open");
    inner->addToolBar("Tools")->addAction("Action");
    inner->setCentralWidget(new QTextEdit("The central widget"));
    auto *dock = new QDockWidget("QDockWidget");
    dock->setWidget(new QListWidget);
    inner->addDockWidget(Qt::LeftDockWidgetArea, dock);
    inner->statusBar()->addWidget(new QLabel("QStatusBar"));
    inner->statusBar()->setSizeGripEnabled(true);

    auto *page = new QWidget;
    auto *grid = new QGridLayout(page);
    grid->addWidget(box("QMdiArea", {mdi}, false), 0, 0, 1, 2);
    grid->addWidget(box("QMainWindow, QDockWidget, QToolBar, QSizeGrip", {inner}, false), 1, 0);
    grid->addWidget(box("QGraphicsView", {view}, false), 1, 1);
    return page;
}

QWidget *dialogsPage(QWidget *window) {
    // A button that runs `open` when it is clicked.
    const auto opener = [](const QString &text, auto open) {
        auto *button = new QPushButton(text);
        QObject::connect(button, &QPushButton::clicked, button, open);
        return button;
    };
    auto *message = opener("QMessageBox", [window] {
        QMessageBox::question(window, "Question", "Do you want to save the changes?",
                              QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    });
    auto *input = opener("QInputDialog", [window] { QInputDialog::getText(window, "Input", "Your name:"); });
    auto *color = opener("QColorDialog", [window] { QColorDialog::getColor(Qt::blue, window); });
    auto *font = opener("QFontDialog", [window] {
        bool ok = false;
        QFontDialog::getFont(&ok, QApplication::font(), window);
    });
    auto *file = opener("QFileDialog", [window] { QFileDialog::getOpenFileName(window, "Open a file"); });
    auto *progress = opener("QProgressDialog", [window] {
        auto *dialog = new QProgressDialog("Working...", "Cancel", 0, 100, window);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->setMinimumDuration(0);
        dialog->setValue(40);
        dialog->show();
    });
    auto *error = opener("QErrorMessage", [window] {
        auto *dialog = new QErrorMessage(window);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->showMessage("Something went wrong.");
    });
    auto *wizard = opener("QWizard", [window] {
        QWizard dialog(window);
        for (const char *title : {"Welcome", "Finish"}) {
            auto *step = new QWizardPage;
            step->setTitle(title);
            step->setSubTitle("A page of a wizard.");
            dialog.addPage(step);
        }
        dialog.exec();
    });
    auto *splash = opener("QSplashScreen", [window] {
        QPixmap picture(360, 200);
        picture.fill(QColor(47, 111, 208));
        auto *screen = new QSplashScreen(picture);
        screen->setAttribute(Qt::WA_DeleteOnClose);
        screen->showMessage("Starting...", Qt::AlignBottom | Qt::AlignHCenter, Qt::white);
        screen->show();
        QTimer::singleShot(2000, screen, &QWidget::close);
    });
    auto *tray = opener("QSystemTrayIcon", [window] {
        if (!QSystemTrayIcon::isSystemTrayAvailable()) {
            QMessageBox::information(window, "QSystemTrayIcon", "There is no system tray here.");
            return;
        }
        auto *icon = new QSystemTrayIcon(window->style()->standardIcon(QStyle::SP_ComputerIcon), window);
        icon->show();
        QTimer::singleShot(5000, icon, &QObject::deleteLater);
    });

    auto *tip = new QLabel("Point here for a QToolTip");
    tip->setToolTip("This is a QToolTip");
    auto *what = new QLabel("QWhatsThis: press the button, then click here");
    what->setWhatsThis("This text answers \"What's this?\".");
    auto *whatButton = opener("What's this?", [] { QWhatsThis::enterWhatsThisMode(); });
    auto *context = new QLabel("Right-click here for a QMenu");
    context->setContextMenuPolicy(Qt::ActionsContextMenu);
    for (const char *name : {"Cut", "Copy", "Paste"})
        context->addAction(new QAction(name, context));
    auto *focused = new QLineEdit("With a QFocusFrame");
    (new QFocusFrame(focused))->setWidget(focused);
    auto *band = new QWidget;
    band->setMinimumHeight(90);
    auto *rubber = new QRubberBand(QRubberBand::Rectangle, band);
    rubber->setGeometry(10, 15, 160, 60);
    rubber->show();

    return columns({box("Dialogs", {message, input, color, font, file, progress, error, wizard}),
                    box("Other windows", {splash, tray}),
                    box("Help and selection", {tip, what, whatButton, context, focused,
                                               new QLabel("QRubberBand:"), band})});
}

class Window : public QMainWindow {
public:
    Window() {
        setWindowTitle("All widgets");
        m_tabs = new QTabWidget;
        m_tabs->addTab(buttonsPage(), "Buttons");
        m_tabs->addTab(inputPage(), "Input");
        m_tabs->addTab(rangesPage(), "Ranges");
        m_tabs->addTab(viewsPage(), "Item views");
        m_tabs->addTab(containersPage(), "Containers");
        m_tabs->addTab(windowsPage(), "Windows");
        m_tabs->addTab(dialogsPage(this), "Dialogs");
        setCentralWidget(m_tabs);

        QMenu *fileMenu = menuBar()->addMenu("&File");
        fileMenu->addAction("&New", QKeySequence::New, this, [] {});
        fileMenu->addAction("&Open...", QKeySequence::Open, this, [] {});
        QMenu *recent = fileMenu->addMenu("Open &recent");
        recent->addAction("acorn.txt");
        fileMenu->addSeparator();
        fileMenu->addAction("&Quit", QKeySequence::Quit, qApp, &QApplication::quit);
        QMenu *viewMenu = menuBar()->addMenu("&View");
        QAction *checkable = viewMenu->addAction("A checkable action");
        checkable->setCheckable(true);
        checkable->setChecked(true);

        QToolBar *bar = addToolBar("Main");
        bar->setMovable(false);
        bar->addWidget(new QLabel(" Style: "));
        m_style = new QComboBox;
        // The factory lists the styles, so a new one is offered here without a change to this program.
        m_style->addItems(QStyleFactory::keys());
        if (!QApplication::style()->name().isEmpty())
            m_style->setCurrentIndex(m_style->findText(QApplication::style()->name(), Qt::MatchFixedString));
        connect(m_style, &QComboBox::currentTextChanged, this,
                [](const QString &name) { QApplication::setStyle(name); });
        bar->addWidget(m_style);
        bar->addSeparator();
        m_dark = new QCheckBox("Dark");
        m_dark->setChecked(QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark);
        connect(m_dark, &QCheckBox::toggled, this, [](bool on) {
            QGuiApplication::styleHints()->setColorScheme(on ? Qt::ColorScheme::Dark : Qt::ColorScheme::Light);
        });
        bar->addWidget(m_dark);
        QAction *disable = bar->addAction("Disable this page");
        disable->setCheckable(true);
        connect(disable, &QAction::toggled, this, [this](bool off) { m_tabs->currentWidget()->setEnabled(!off); });
        connect(m_tabs, &QTabWidget::currentChanged, disable,
                [this, disable] { disable->setChecked(!m_tabs->currentWidget()->isEnabled()); });

        statusBar()->showMessage("Choose a style and a color scheme in the tool bar.");
        resize(1200, 780);
    }

    // Saves a picture of each tab in `directory`; false if one could not be saved.
    bool shoot(const QString &directory) {
        QDir().mkpath(directory);
        bool ok = true;
        for (int i = 0; i < m_tabs->count(); ++i) {
            m_tabs->setCurrentIndex(i);
            for (int turn = 0; turn < 10; ++turn)
                QCoreApplication::processEvents();
            QString name = m_tabs->tabText(i).toLower();
            name.replace(' ', '-');
            ok = grab().save(directory + '/' + name + ".png") && ok;
        }
        return ok;
    }

    QCheckBox *dark() const { return m_dark; }
    QComboBox *styles() const { return m_style; }

private:
    QTabWidget *m_tabs = nullptr;
    QComboBox *m_style = nullptr;
    QCheckBox *m_dark = nullptr;
};

} // namespace

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    const QStringList arguments = app.arguments();
    // The value that follows `option`, or nothing.
    const auto value = [&arguments](const char *option) {
        const qsizetype at = arguments.indexOf(option);
        return at >= 0 && at + 1 < arguments.size() ? arguments.at(at + 1) : QString();
    };
    if (const QString name = value("--style"); !name.isEmpty() && !QApplication::setStyle(name)) {
        std::fprintf(stderr, "No style %s; there are: %s\n", qPrintable(name),
                     qPrintable(QStyleFactory::keys().join(", ")));
        return 1;
    }

    Window window;
    if (const QString name = value("--style"); !name.isEmpty())
        window.styles()->setCurrentIndex(window.styles()->findText(name, Qt::MatchFixedString));
    if (arguments.contains("--dark"))
        window.dark()->setChecked(true);
    window.show();
    if (const QString directory = value("--shots"); !directory.isEmpty())
        return window.shoot(directory) ? 0 : 1;
    return app.exec();
}
