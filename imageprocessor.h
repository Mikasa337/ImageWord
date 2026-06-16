#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <QMainWindow>
#include <QImage>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QComboBox>
#include <QSpinBox>
#include <QToolBar>
#include <QFontComboBox>
#include <QToolButton>
#include <QTextCharFormat>
#include "showwidget.h"

class ImageProcessor : public QMainWindow
{
    Q_OBJECT

public:
    ImageProcessor(QWidget *parent = nullptr);
    ~ImageProcessor();

    void createAction();
    void createMenus();
    void createToolBars();
    void loadFile(QString filename);
    void mergeFormat(QTextCharFormat fmt);
    void updateStatusBar();

private slots:
    void showOpenFile();
    void showNewFile();
    void showOpenImage();
    void showPrintText();
    void showPrintImage();
    void showZoomIn();
    void showZoomOut();
    void showRotate90();
    void showRotate180();
    void showRotate270();
    void showMirrorVertical();
    void showMirrorHorizontal();

    void showFontComboBox(QFont comboFont);
    void showSizeSpinBox(QString spinValue);
    void showBoldBtn();
    void showItalicBtn();
    void showUnderLineBtn();
    void showColorBtn();
    void showCurrentFormatChanged(const QTextCharFormat& fmt);

    void showSaveFile();
    void showSaveAsFile();

private:
    QMenu* fileMenu;
    QMenu* zoomMenu;
    QMenu* rotateMenu;
    QMenu* pictureMenu;
    QMenu* mirrorMenu;

    QImage img;
    QString fileName;
    QString currentFilePath;
    bool isSaved;
    ShowWidget* showWidget;

    QAction* openFileAction;
    QAction* newFileAction;
    QAction* openImageAction;
    QAction* saveFileAction;
    QAction* saveAsFileAction;
    QAction* exitAction;
    QAction* printTextAction;
    QAction* printImageAction;

    QAction* copyAction;
    QAction* cutAction;
    QAction* pasteAction;
    QAction* aboutAction;
    QAction* zoomInAction;
    QAction* zoomOutAction;
    QAction* rotate90Action;
    QAction* rotate180Action;
    QAction* rotate270Action;
    QAction* mirrorVerticalAction;
    QAction* mirrorHorizontalAction;
    QAction* undoAction;
    QAction* redoAction;

    QToolBar* fileTool;
    QToolBar* zoomTool;
    QToolBar* pictureTool;
    QToolBar* rotateTool;
    QToolBar* mirrorTool;
    QToolBar* doToolBar;

    QLabel* fontLabel1;
    QFontComboBox* fontComboBox;
    QLabel* fontLabel2;
    QComboBox* sizeComboBox;
    QToolButton* boldBtn;
    QToolButton* italicBtn;
    QToolButton* underLineBtn;
    QToolButton* colorBtn;
    QToolBar* fontToolBar;

    QLabel* wordCountLabel;
    QLabel* pageCountLabel;
};

#endif
