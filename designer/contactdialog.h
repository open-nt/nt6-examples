// MIT License - see LICENSE
//
// The contact form of designer/contactdialog.ui as a class: ntuic compiles the form to ui_contactdialog.h, and the
// class adds what the form cannot say, here the check of the fields before the dialog is accepted.
#pragma once

#include <QDialog>

#include "ui_contactdialog.h"

class ContactDialog : public QDialog {
    Q_OBJECT

public:
    explicit ContactDialog(QWidget *parent = nullptr);

    // The fields as one line of text, for the console.
    QString summary() const;

public slots:
    void accept() override;

private:
    Ui::ContactDialog ui;
};
