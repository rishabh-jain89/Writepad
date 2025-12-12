#include "notepad.h"
#include "findReplaceDialog.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QApplication>
#include <QCloseEvent>
#include <QMessageBox>
#include <QFontDialog>
#include <QSettings>
#include <QPushButton>

Notepad::Notepad(){
    textEdit = new QTextEdit();
    this->setCentralWidget(textEdit);

    openAction = new QAction(tr("&Open"), this);
    saveAction = new QAction(tr("&Save"), this);
    saveAsAction = new QAction(tr("&Save as"), this);
    exitAction = new QAction(tr("&Exit"), this);

    fileMenu = menuBar() -> addMenu(tr("&File"));
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addAction(saveAsAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    connect(openAction, &QAction::triggered, this, &Notepad::open);
    connect(saveAction, &QAction::triggered, this , &Notepad::save);
    connect(saveAsAction, &QAction::triggered, this, &Notepad::saveAs);
    connect(exitAction, &QAction::triggered, this, &Notepad::quit);

    copyAction = new QAction(tr("&Copy"), this);
    findReplaceDialog = new FindReplaceDialog(this);
    findReplaceAction = new QAction(tr("&Find && Replace"), this);

    editMenu = menuBar() -> addMenu(tr("&Edit"));
    editMenu->addAction(copyAction);
    editMenu->addAction(findReplaceAction);

    connect(copyAction, &QAction::triggered, this, &Notepad::copy);
    connect(findReplaceAction, &QAction::triggered, this, &Notepad::find);
    connect(findReplaceDialog->nextButton, &QPushButton::clicked, this, &Notepad::findNext);
    connect(findReplaceDialog->prevButton, &QPushButton::clicked, this, &Notepad::findPrev);
    connect(findReplaceDialog->replaceButton, &QPushButton::clicked, this, &Notepad::replace);
    connect(findReplaceDialog->replaceAllButton, &QPushButton::clicked, this, &Notepad::replaceAll);

    selectFontAction = new QAction(tr("&Font"), this);
    colorAction = new QAction(tr("&Color"), this);
    themeAction = new QAction(tr("&Theme"), this);
    resetThemeAction = new QAction(tr("&Default Theme"));

    formatMenu = menuBar() -> addMenu(tr("&Format"));
    formatMenu->addAction(selectFontAction);
    formatMenu->addAction(colorAction);
    formatMenu->addAction(themeAction);
    formatMenu->addAction(resetThemeAction);

    connect(selectFontAction, &QAction::triggered, this, &Notepad::selectFont);
    connect(colorAction, &QAction::triggered, this, &Notepad::selectColor);
    connect(themeAction, &QAction::triggered, this, &Notepad::selectTheme);
    connect(resetThemeAction, &QAction::triggered, this, &Notepad::resetTheme);

    aboutAction = new QAction(tr("&About"), this);

    helpMenu = menuBar() -> addMenu(tr("&Help"));
    helpMenu->addAction(aboutAction);

    connect(aboutAction, &QAction::triggered, this, &Notepad::about);

    openAction->setShortcut(QKeySequence::Open);
    saveAction->setShortcut(QKeySequence::Save);
    copyAction->setShortcut(QKeySequence::Copy);

    openAction->setIcon(QIcon::fromTheme("document-open"));
    saveAction->setIcon(QIcon::fromTheme("document-save"));
    copyAction->setIcon(QIcon::fromTheme("edit-copy"));

    QSettings settings("rishabh-jain89", "UbuntuNotepad");
    QVariant value = settings.value("editorFont", QApplication::font());
    textEdit->setFont(value.value<QFont>());
    restoreGeometry(settings.value("geometry").toByteArray());
    restoreState(settings.value("windowState").toByteArray());
    QColor textColor = settings.value("textPalette").value<QColor>();
    QColor baseColor = settings.value("themePalette").value<QColor>();

    QPalette p = textEdit->palette();
    if(textColor.isValid()){
        p.setColor(QPalette::Text, textColor);
    }
    if(baseColor.isValid()){
        p.setColor(QPalette::Base, baseColor);
    }
    textEdit->setPalette(p);

}

void Notepad::open(){
    QString fileName = QFileDialog::getOpenFileName(this, tr("&Open File"));

    if(fileName.isEmpty()){
        return ;
    }

    QFile file(fileName);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        return ;
    }

    QTextStream in(&file);
    QString text = in.readAll();
    textEdit->setText(text);
    file.close();

    this->currentFile = fileName;
    setWindowTitle(currentFile);
}

bool Notepad::save(){
    QString fileName;
    if(currentFile.isEmpty()){
        fileName = QFileDialog::getSaveFileName(this, tr("&Save File"));
        this->currentFile = fileName;
    }
    else{
        fileName = currentFile;
    }

    if(fileName.isEmpty()){
        return false;
    }

    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        return false;
    }

    QTextStream out(&file);
    out<<textEdit->toPlainText();
    file.close();
    setWindowTitle(currentFile);
    textEdit->document()->setModified(false);
    return true;
}

bool Notepad::saveAs(){
    QString fileName = QFileDialog::getSaveFileName(this, tr("&Save As"));
    if(fileName.isEmpty()){
        return false;
    }
    this->currentFile = fileName;
    bool saved = save();
    return saved;
}

void Notepad::quit(){
    QApplication::quit();
}

void Notepad::copy(){
    textEdit->copy();
}

void Notepad::find(){
    this->findReplaceDialog->show();
    this->findReplaceDialog->activateWindow();
}

void Notepad::findNext(){
    QString searchString = this->findReplaceDialog->searchInput->text();
    if(!searchString.isEmpty()){
        bool found = textEdit->find(searchString);
        if(!found){
            textEdit->moveCursor(QTextCursor::Start);
            if(!textEdit->find(searchString)){
                QMessageBox::information(this, tr("Find"), tr("Text Not Found."));
            }
        }
    }
}

void Notepad::findPrev() {
    QString searchString = this->findReplaceDialog->searchInput->text();
    if(!searchString.isEmpty()){
        bool found = textEdit->find(searchString, QTextDocument::FindBackward);
        if(!found){
            textEdit->moveCursor(QTextCursor::End);
            if(!textEdit->find(searchString, QTextDocument::FindBackward)){
                QMessageBox::information(this, tr("Find"), tr("Text Not Found."));
            }
        }
    }
}

void Notepad::replace(){
    QString replaceString = this->findReplaceDialog->replaceInput->text();

    QTextCursor cursor = textEdit->textCursor();
    QString findString = this->findReplaceDialog->searchInput->text();
    if(!cursor.hasSelection()){
        findNext();
    }
    if(cursor.selectedText() == findString){
        textEdit->insertPlainText(replaceString);
        findNext();
    }
}

void Notepad::replaceAll() {
    QString findString = this->findReplaceDialog->searchInput->text();
    QString replaceString = this->findReplaceDialog->replaceInput->text();
    QTextCursor cursor = textEdit->textCursor();
    textEdit->moveCursor(QTextCursor::Start);
    while(textEdit->find(findString)){
        textEdit->insertPlainText(replaceString);
    }
    textEdit->setTextCursor(cursor);
}

void Notepad::closeEvent(QCloseEvent* event){
    QSettings settings("rishabh-jain89", "UbuntuNotepad");
    settings.setValue("geometry",saveGeometry());
    settings.setValue("windowState", saveState());
    settings.setValue("themePalette", textEdit->palette().color(QPalette::Base));
    settings.setValue("textPalette", textEdit->palette().color(QPalette::Text));
    bool modified = textEdit->document()->isModified();
    if(modified) {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Save Changes?", "Do you want to save the modified changes?",
                                     QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        if (reply == QMessageBox::Save){
            bool saved = save();
            if(saved){
                event->accept();
            }
            else {
                event->ignore();
            }
        }
        else if( reply == QMessageBox::Discard){
            event->accept();
        }
        else{
            event->ignore();
        }
    }
    else {
        event->accept();
    }
}

void Notepad::selectFont(){
    bool ok ;
    QFont font = QFontDialog::getFont(&ok, textEdit->font(), this);
    if(ok){
        textEdit->setFont(font);
        QSettings settings("rishabh-jain89", "UbuntuNotepad");
        settings.setValue("editorFont", font);
    }
    textEdit->document()->setModified(false);
}

void Notepad::selectColor() {
    QColor color = QColorDialog::getColor(Qt::white, this, tr("Select Text Color"));
    if(color.isValid()){
        textEdit->setTextColor(color);
    }
    textEdit->document()->setModified(false);
}

void Notepad::selectTheme() {
    QColor bgColor = QColorDialog::getColor(Qt::white, this, tr("Select Theme Color"), QColorDialog::ShowAlphaChannel);

    if(bgColor.isValid()){
        int r = 255 - bgColor.red();
        int g = 255 - bgColor.green();
        int b = 255 - bgColor.blue();
        int transparency = 127;
        QColor inverseColor(r, g, b, transparency);

        QPalette p = textEdit->palette();
        p.setColor(QPalette::Base, bgColor);
        p.setColor(QPalette::Text, inverseColor);
        textEdit->setPalette(p);
    }
    textEdit->document()->setModified(false);
}

void Notepad::resetTheme() {
    textEdit->setPalette(QApplication::palette());
    textEdit->document()->setModified(false);
}

void Notepad::about() {
    QMessageBox::information(this, tr("About"), tr("Made by Rishabh Jain \nGithub Profile:"));
}