#pragma once

#include <QMainWindow>
#include <QTextEdit>
#include <QObject>
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QCloseEvent>
#include <QFontDialog>
#include <QInputDialog>
#include <QColorDialog>

class FindReplaceDialog;

class Notepad: public QMainWindow {
    Q_OBJECT
public:
    Notepad();
private slots:
    void open();
    bool save();
    bool saveAs();
    void quit();

    void copy();
    void find();
    void findNext();
    void findPrev();
    void replace();
    void replaceAll();

    void selectFont();
    void selectColor();
    void selectTheme();
    void resetTheme();

    void about();
private:
    QTextEdit *textEdit;

    QMenu *fileMenu;
    QAction *openAction;
    QAction *saveAction;
    QAction *saveAsAction;
    QAction *exitAction;

    QMenu *editMenu;
    QAction *copyAction;
    QAction *findReplaceAction;

    QMenu *formatMenu;
    QAction *selectFontAction;
    QAction *colorAction;
    QAction *themeAction;
    QAction *resetThemeAction;

    QMenu *helpMenu;
    QAction *aboutAction;

    QString currentFile;

    FindReplaceDialog * findReplaceDialog;
protected :
    void closeEvent(QCloseEvent* event) override;

};