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
#include <QTabWidget>

class FindReplaceDialog;

class Notepad: public QMainWindow {
    Q_OBJECT
public:
    Notepad();
private slots:
    void newDocument();
    bool closeTab(int index);
    void open();
    bool save(QTextEdit *editor);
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

    bool maybeSave(QTextEdit *editor);
private:
    QTabWidget *tabWidget;

    QMenu *fileMenu;
    QAction *newWindowAction;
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

    FindReplaceDialog * findReplaceDialog;
protected :
    void closeEvent(QCloseEvent* event) override;

};