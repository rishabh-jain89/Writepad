#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>

class FindReplaceDialog : public QDialog{
    Q_OBJECT
public :
    explicit FindReplaceDialog(QWidget * parent = nullptr);

    QLineEdit * searchInput;
    QPushButton *nextButton;
    QPushButton *prevButton;

    QLineEdit *replaceInput;
    QPushButton *replaceButton;
    QPushButton *replaceAllButton;

};
