// MIT License - see LICENSE
#include "contactdialog.h"

#include <QMessageBox>
#include <QPushButton>

ContactDialog::ContactDialog(QWidget *parent) : QDialog(parent) {
    // Makes the widgets, the layouts and the connections of the form, with this dialog as their parent.
    ui.setupUi(this);
    // The form connects rejected() to reject() itself; accepted() goes to the check below.
    connect(ui.buttonBox, &QDialogButtonBox::accepted, this, &ContactDialog::accept);
    // OK stays disabled until there is a name and an address.
    const auto update = [this] {
        ui.buttonBox->button(QDialogButtonBox::Ok)
            ->setEnabled(!ui.nameEdit->text().isEmpty() && ui.emailEdit->text().contains(QLatin1Char('@')));
    };
    connect(ui.nameEdit, &QLineEdit::textChanged, this, update);
    connect(ui.emailEdit, &QLineEdit::textChanged, this, update);
    update();
}

QString ContactDialog::summary() const {
    return QStringLiteral("%1 <%2>, %3: %4%5")
        .arg(ui.nameEdit->text(), ui.emailEdit->text(), ui.topicCombo->currentText(), ui.messageEdit->toPlainText(),
             ui.copyCheck->isChecked() ? QStringLiteral(" (copy)") : QString());
}

void ContactDialog::accept() {
    if (ui.messageEdit->toPlainText().trimmed().isEmpty()) {
        QMessageBox::warning(this, windowTitle(), tr("Please write a message."));
        ui.messageEdit->setFocus();
        return;
    }
    QDialog::accept();
}
