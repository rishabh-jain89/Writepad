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
#include <QFileInfo>

Notepad::Notepad(){
    tabWidget = new QTabWidget();
    this->setCentralWidget(tabWidget);
    tabWidget->setTabsClosable(false);

    newDocument();

    newWindowAction = new QAction(tr("&New Tab"), this);
    openAction = new QAction(tr("&Open"), this);
    saveAction = new QAction(tr("&Save"), this);
    saveAsAction = new QAction(tr("&Save as"), this);
    exitAction = new QAction(tr("&Exit"), this);

    fileMenu = menuBar() -> addMenu(tr("&File"));
    fileMenu->addAction(newWindowAction);
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addAction(saveAsAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    connect(newWindowAction, &QAction::triggered, this, &Notepad::newDocument);
    connect(tabWidget, &QTabWidget::tabCloseRequested, this, &Notepad::closeTab);
    connect(openAction, &QAction::triggered, this, &Notepad::open);
    connect(saveAction, &QAction::triggered, [this](){save(nullptr);});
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
    restoreGeometry(settings.value("geometry").toByteArray());
    restoreState(settings.value("windowState").toByteArray());
}

void Notepad::newDocument(){
    QTextEdit* newTab = new QTextEdit();
    newTab->setAcceptRichText(false);
    this->tabWidget->addTab(newTab, tr("Untitled"));
    int currentIndex = tabWidget->count()-1;
    tabWidget->setCurrentIndex(currentIndex);
    QSettings settings("rishabh-jain89", "UbuntuNotepad");
    QVariant value = settings.value("editorFont", QApplication::font());
    QColor textColor = settings.value("textPalette").value<QColor>();
    QColor baseColor = settings.value("themePalette").value<QColor>();
    newTab->setFont(value.value<QFont>());
    QPalette p = newTab->palette();
    if(textColor.isValid()){
        p.setColor(QPalette::Text, textColor);
    }
    if(baseColor.isValid()){
        p.setColor(QPalette::Base, baseColor);
    }
    newTab->setPalette(p);
    if(tabWidget->count()>1){
        tabWidget->setTabsClosable(true);
    }
}

bool Notepad::closeTab(int index){

    QTextEdit *currentTabEdit = qobject_cast<QTextEdit*>(this->tabWidget->widget(index));
    bool done = maybeSave(currentTabEdit);
    if(done){
        this->tabWidget->removeTab(index);
        delete currentTabEdit;
        if(tabWidget->count() == 1){
            tabWidget->setTabsClosable(false);
        }
        return true;
    }
    else{
        return false;
    }
}

void Notepad::open(){
    QString filePath = QFileDialog::getOpenFileName(this, tr("&Open File"));

    if(filePath.isEmpty()){
        return ;
    }

    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        return ;
    }

    newDocument();
    QTextEdit *currentTabEdit = qobject_cast<QTextEdit*>(this->tabWidget->currentWidget());
    QTextStream in(&file);
    QString text = in.readAll();
    currentTabEdit->setText(text);
    file.close();

    currentTabEdit->setProperty("filePath", filePath);

    QFileInfo fileInfo(filePath);
    tabWidget->setTabText(tabWidget->currentIndex(), fileInfo.fileName());
    currentTabEdit->document()->setModified(false);
}

bool Notepad::save(QTextEdit *editor){
    QTextEdit *currentTabEdit = editor== nullptr?qobject_cast<QTextEdit*>(this->tabWidget->currentWidget()):editor;
    QString filePath;
    if(currentTabEdit->property("filePath").toString().isEmpty()){
        filePath = QFileDialog::getSaveFileName(this, tr("&Save File"));
        currentTabEdit->setProperty("filePath", filePath);
    }
    else{
        filePath = currentTabEdit->property("filePath").toString();
    }

    if(filePath.isEmpty()){
        return false;
    }

    QFile file(filePath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        return false;
    }

    QTextStream out(&file);
    out<<currentTabEdit->toPlainText();
    QFileInfo fileInfo(filePath);
    tabWidget->setTabText(tabWidget->currentIndex(), fileInfo.fileName());
    currentTabEdit->document()->setModified(false);
    file.close();
    return true;
}

bool Notepad::saveAs(){
    QTextEdit *currentTabEdit = qobject_cast<QTextEdit*>(this->tabWidget->currentWidget());
    QString filePath = QFileDialog::getSaveFileName(this, tr("&Save As"));
    QString temp = currentTabEdit->property("filePath").toString();
    if(filePath.isEmpty()){
        return false;
    }
    currentTabEdit->setProperty("filePath", filePath);
    bool saved = save(nullptr);
    if(!saved){
        currentTabEdit->setProperty("filePath", temp);
        QFileInfo fileInfo(temp);
        tabWidget->setTabText(tabWidget->currentIndex(), fileInfo.fileName());
    }
    return saved;
}

void Notepad::quit(){
    QApplication::quit();
}

void Notepad::copy(){
    QTextEdit *currentEditor = qobject_cast<QTextEdit*>(this->tabWidget->currentWidget());
    currentEditor->copy();
}

void Notepad::find(){
    this->findReplaceDialog->show();
    this->findReplaceDialog->activateWindow();
}

void Notepad::findNext(){
    QString searchString = this->findReplaceDialog->searchInput->text();
    if(!searchString.isEmpty()){
        QTextEdit *currentEditor = qobject_cast<QTextEdit*>(this->tabWidget->currentWidget());
        bool found = currentEditor>find(searchString);
        if(!found){
            currentEditor->moveCursor(QTextCursor::Start);
            if(!currentEditor->find(searchString)){
                QMessageBox::information(this, tr("Find"), tr("Text Not Found."));
            }
        }
    }
}

void Notepad::findPrev() {
    QString searchString = this->findReplaceDialog->searchInput->text();
    if(!searchString.isEmpty()){
        QTextEdit *currentEditor = qobject_cast<QTextEdit*>(this->tabWidget->currentWidget());
        bool found = currentEditor->find(searchString, QTextDocument::FindBackward);
        if(!found){
            currentEditor->moveCursor(QTextCursor::End);
            if(!currentEditor->find(searchString, QTextDocument::FindBackward)){
                QMessageBox::information(this, tr("Find"), tr("Text Not Found."));
            }
        }
    }
}

void Notepad::replace(){
    QString replaceString = this->findReplaceDialog->replaceInput->text();

    QTextEdit *currentEditor = qobject_cast<QTextEdit*>(this->tabWidget->currentWidget());
    QTextCursor cursor = currentEditor->textCursor();
    QString findString = this->findReplaceDialog->searchInput->text();
    if(!cursor.hasSelection()){
        findNext();
    }
    if(cursor.selectedText() == findString){
        currentEditor->insertPlainText(replaceString);
        findNext();
    }
}

void Notepad::replaceAll() {
    QString findString = this->findReplaceDialog->searchInput->text();
    QString replaceString = this->findReplaceDialog->replaceInput->text();
    QTextEdit *currentEditor = qobject_cast<QTextEdit*>(this->tabWidget->currentWidget());
    QTextCursor cursor = currentEditor->textCursor();
    currentEditor->moveCursor(QTextCursor::Start);
    while(currentEditor->find(findString)){
        currentEditor->insertPlainText(replaceString);
    }
    currentEditor->setTextCursor(cursor);
}

void Notepad::closeEvent(QCloseEvent* event){
    QSettings settings("rishabh-jain89", "UbuntuNotepad");
    settings.setValue("geometry",saveGeometry());
    settings.setValue("windowState", saveState());
    QTextEdit *currentEditor = qobject_cast<QTextEdit*>(this->tabWidget->currentWidget());
    if(currentEditor != nullptr){
        settings.setValue("themePalette", currentEditor->palette().color(QPalette::Base));
        settings.setValue("textPalette", currentEditor->palette().color(QPalette::Text));
    }
    int totalTabs = tabWidget -> count();
    for(int i=totalTabs-1;i>=0;i--){
        bool status = closeTab(i);
        if(!status){
            event->ignore();
            return ;
        }
    }
    event->accept();
}

void Notepad::selectFont(){
    bool ok ;
    QTextEdit *currentEdit = qobject_cast<QTextEdit*>(this->tabWidget->currentWidget());
    QFont font = QFontDialog::getFont(&ok, currentEdit->font(), this);
    if(ok){
        int totalTabs = tabWidget->count();
        for(int i=0;i<totalTabs;i++){
            QTextEdit *currentTab = qobject_cast<QTextEdit*>(this->tabWidget->widget(i));
            currentTab->setFont(font);
        }
        QSettings settings("rishabh-jain89", "UbuntuNotepad");
        settings.setValue("editorFont", font);
    }
}

void Notepad::selectColor() {
    QColor color = QColorDialog::getColor(Qt::white, this, tr("Select Text Color"));
    if(color.isValid()){
        int totalTabs = tabWidget->count();
        for(int i=0;i<totalTabs;i++){
            QTextEdit *currentTab = qobject_cast<QTextEdit*>(this->tabWidget->widget(i));
            currentTab->setTextColor(color);
            currentTab->document()->setModified(false);
        }
    }
}

void Notepad::selectTheme() {
    QColor bgColor = QColorDialog::getColor(Qt::white, this, tr("Select Theme Color"), QColorDialog::ShowAlphaChannel);

    if(bgColor.isValid()){
        int r = 255 - bgColor.red();
        int g = 255 - bgColor.green();
        int b = 255 - bgColor.blue();
        int transparency = 127;
        QColor inverseColor(r, g, b, transparency);

        int totalTabs = tabWidget->count();
        for(int i=0;i<totalTabs;i++){
            QTextEdit *currentTab = qobject_cast<QTextEdit*>(this->tabWidget->widget(i));
            QPalette p = currentTab->palette();
            p.setColor(QPalette::Base, bgColor);
            p.setColor(QPalette::Text, inverseColor);
            currentTab->setPalette(p);
            currentTab->document()->setModified(false);
        }
    }
}

void Notepad::resetTheme() {
    int totalTabs = tabWidget->count();
    for(int i=0;i<totalTabs;i++){
        QTextEdit *currentTab = qobject_cast<QTextEdit*>(this->tabWidget->widget(i));
        currentTab->setPalette(QApplication::palette());
        currentTab->document()->setModified(false);
    }
}

void Notepad::about() {
    QMessageBox::information(this, tr("About"), tr("Made by Rishabh Jain \nGithub Profile:"));
}

bool Notepad::maybeSave(QTextEdit *editor) {
    bool modified = editor->document()->isModified();
    if(modified) {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Save Changes?", "Do you want to save the modified changes?",
                                      QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        if (reply == QMessageBox::Save){
            bool saved = save(editor);
            if(saved){
                return true;
            }
            else {
                return false;
            }
        }
        else if( reply == QMessageBox::Discard){
            return true;
        }
        else{
            return false;
        }
    }
    return true;
}