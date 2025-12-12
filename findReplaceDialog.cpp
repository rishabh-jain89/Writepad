#include "findReplaceDialog.h"
#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>

FindReplaceDialog::FindReplaceDialog(QWidget *parent) : QDialog(parent){
    setWindowTitle(tr("Find"));

    QLabel *findLabel = new QLabel(tr("Find:"));
    searchInput = new QLineEdit;
    nextButton = new QPushButton(tr(">"));
    prevButton = new QPushButton(tr("<"));

    QLabel *replaceLabel = new QLabel(tr("Replace:"));
    replaceInput = new QLineEdit;
    replaceButton = new QPushButton(tr("Replace"));
    replaceAllButton = new QPushButton(tr("Replace All"));

    QGridLayout *layout = new QGridLayout;

    layout->addWidget(findLabel, 0, 0);
    layout->addWidget(searchInput, 0, 1);
    layout->addWidget(prevButton, 0, 2);
    layout->addWidget(nextButton, 0, 3);
    layout->addWidget(replaceLabel, 1, 0);
    layout->addWidget(replaceInput, 1, 1);
    layout->addWidget(replaceButton, 1, 2);
    layout->addWidget(replaceAllButton, 1, 3);

    setLayout(layout);
}