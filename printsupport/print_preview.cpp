// MIT License - see LICENSE
//
// Prints a short multi-page report with Nt Print Support:
//
//   print_preview                   a window with Print..., Preview... and Page setup... buttons
//   print_preview --pdf out.pdf     writes the report to a PDF file and exits
//
// One function, printReport(), paints the pages; the print dialog, the preview and the PDF file all use it.
#include <QtGui/qpainter.h>
#include <QtPrintSupport/qpagesetupdialog.h>
#include <QtPrintSupport/qprintdialog.h>
#include <QtPrintSupport/qprinter.h>
#include <QtPrintSupport/qprinterinfo.h>
#include <QtPrintSupport/qprintpreviewdialog.h>
#include <QtWidgets/qapplication.h>
#include <QtWidgets/qboxlayout.h>
#include <QtWidgets/qlabel.h>
#include <QtWidgets/qpushbutton.h>

#include <algorithm>
#include <cstdio>
#include <cstring>

static const int kRows = 120; // lines of the report, enough for a few pages

// Paints the report on `printer`, a page at a time, honouring the page range the user chose.
static bool printReport(QPrinter *printer) {
    QPainter painter(printer);
    if (!painter.isActive())
        return false;
    const QRect page = printer->pageRect(QPrinter::DevicePixel).toRect();
    const int width = page.width();
    const int height = page.height();

    QFont body("Sans Serif", 10);
    QFont title("Sans Serif", 16, QFont::Bold);
    painter.setFont(body);
    const int line = painter.fontMetrics().height() * 3 / 2;
    const int top = line * 3;            // room for the title
    const int bottom = height - line * 2; // room for the page number
    const int perPage = (bottom - top) / line;
    const int pages = (kRows + perPage - 1) / perPage;

    int first = 1, last = pages;
    if (printer->printRange() == QPrinter::PageRange && printer->fromPage() > 0) {
        first = std::max(1, printer->fromPage());
        last = std::min(pages, printer->toPage());
    }

    for (int number = first; number <= last; ++number) {
        if (number > first)
            printer->newPage();
        painter.setFont(title);
        painter.setPen(QColor(30, 60, 110));
        painter.drawText(QRect(0, 0, width, line * 2), Qt::AlignLeft | Qt::AlignVCenter, "Sensor log");
        painter.drawLine(0, line * 2, width, line * 2);

        painter.setFont(body);
        painter.setPen(Qt::black);
        for (int i = 0; i < perPage; ++i) {
            const int row = (number - 1) * perPage + i;
            if (row >= kRows)
                break;
            const int y = top + i * line;
            if (row % 2 == 0)
                painter.fillRect(QRect(0, y, width, line), QColor(238, 242, 248));
            const QString text = QString("Reading %1").arg(row + 1, 3);
            const QString value = QString("%1 °C").arg(20.0 + (row % 17) * 0.4, 0, 'f', 1);
            painter.drawText(QRect(line / 2, y, width / 2, line), Qt::AlignLeft | Qt::AlignVCenter, text);
            painter.drawText(QRect(width / 2, y, width / 2 - line / 2, line), Qt::AlignRight | Qt::AlignVCenter,
                             value);
        }
        painter.setPen(Qt::darkGray);
        painter.drawText(QRect(0, bottom, width, line * 2), Qt::AlignCenter,
                         QString("Page %1 of %2").arg(number).arg(pages));
    }
    return true;
}

int main(int argc, char **argv) {
    if (argc == 3 && std::strcmp(argv[1], "--pdf") == 0) {
        QApplication app(argc, argv); // fonts
        QPrinter printer;
        printer.setOutputFileName(QString::fromLocal8Bit(argv[2])); // .pdf: PdfFormat
        printer.setDocName("Sensor log");
        if (!printReport(&printer) || printer.printerState() == QPrinter::Error) {
            std::fprintf(stderr, "could not write %s\n", argv[2]);
            return 1;
        }
        std::printf("wrote %s\n", argv[2]);
        return 0;
    }

    QApplication app(argc, argv);
    QPrinter printer;
    printer.setDocName("Sensor log");

    QWidget window;
    window.setWindowTitle("Print preview");
    auto *layout = new QVBoxLayout(&window);
    const QString destination = printer.outputFormat() == QPrinter::NativeFormat
                                    ? "Default printer: " + printer.printerName()
                                    : QString("No printers found: printing writes a PDF file");
    layout->addWidget(new QLabel(destination));
    auto *print = new QPushButton("Print...");
    auto *preview = new QPushButton("Preview...");
    auto *setup = new QPushButton("Page setup...");
    layout->addWidget(print);
    layout->addWidget(preview);
    layout->addWidget(setup);

    QObject::connect(print, &QPushButton::clicked, &window, [&] {
        QPrintDialog dialog(&printer, &window);
        dialog.setMinMax(1, 99);
        if (dialog.exec() == QDialog::Accepted)
            printReport(&printer);
    });
    QObject::connect(preview, &QPushButton::clicked, &window, [&] {
        QPrintPreviewDialog dialog(&printer, &window);
        QObject::connect(&dialog, &QPrintPreviewDialog::paintRequested, &window, printReport);
        dialog.exec();
    });
    QObject::connect(setup, &QPushButton::clicked, &window, [&] {
        QPageSetupDialog dialog(&printer, &window);
        dialog.exec();
    });

    window.show();
    return app.exec();
}
