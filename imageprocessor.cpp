#include "imageprocessor.h"
#include <QApplication>
#include <QFileDialog>
#include <QDebug>
#include <QPrintDialog>
#include <QPrinter>
#include <QPainter>
#include <QColorDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QFontDatabase>
#include <QStatusBar>

ImageProcessor::ImageProcessor(QWidget *parent)
    : QMainWindow(parent)
    , isSaved(false)
{
    setWindowTitle("Easy Word");

    showWidget = new ShowWidget(this);
    setCentralWidget(showWidget);

    // 初始化状态栏标签
    wordCountLabel = new QLabel("总字符数: 0", this);
    pageCountLabel = new QLabel("总页数: 1", this);
    statusBar()->addPermanentWidget(pageCountLabel);
    statusBar()->addPermanentWidget(wordCountLabel);

    // 字体工具栏初始化
    fontLabel1 = new QLabel("字体:");
    fontComboBox = new QFontComboBox();
    fontComboBox->setFontFilters(QFontComboBox::ScalableFonts);
    fontLabel2 = new QLabel("字号:");
    sizeComboBox = new QComboBox();
    QFontDatabase db;
    foreach(int size, db.standardSizes())
        sizeComboBox->addItem(QString::number(size));

    boldBtn = new QToolButton();
    boldBtn->setIcon(QIcon("bold.png"));
    boldBtn->setCheckable(true);
    italicBtn = new QToolButton();
    italicBtn->setIcon(QIcon("italic.png"));
    italicBtn->setCheckable(true);
    underLineBtn = new QToolButton();
    underLineBtn->setIcon(QIcon("underline.png"));
    underLineBtn->setCheckable(true);
    colorBtn = new QToolButton();
    colorBtn->setIcon(QIcon("color.png"));
    colorBtn->setCheckable(true);

    createAction();
    createMenus();
    createToolBars();

    connect(fontComboBox,SIGNAL(currentFontChanged(QFont)),this,SLOT(showFontComboBox(QFont)));
    connect(sizeComboBox,SIGNAL(textActivated(QString)),this,SLOT(showSizeSpinBox(QString)));
    connect(boldBtn,SIGNAL(clicked()),this,SLOT(showBoldBtn()));
    connect(italicBtn,SIGNAL(clicked()),this,SLOT(showItalicBtn()));
    connect(underLineBtn,SIGNAL(clicked()),this,SLOT(showUnderLineBtn()));
    connect(colorBtn,SIGNAL(clicked()),this,SLOT(showColorBtn()));
    connect(showWidget->text,SIGNAL(currentCharFormatChanged(const QTextCharFormat&)),this,SLOT(showCurrentFormatChanged(const QTextCharFormat&)));
    connect(showWidget->text, &QTextEdit::textChanged, this, &ImageProcessor::updateStatusBar);
}

ImageProcessor::~ImageProcessor()
{
}

void ImageProcessor::updateStatusBar()
{
    int wordCount = showWidget->text->toPlainText().length();
    wordCountLabel->setText(QString("总字符数: %1").arg(wordCount));

    QTextDocument* doc = showWidget->text->document();
    int pageHeight = 842;
    int totalHeight = doc->size().height();
    int pageCount = totalHeight <= pageHeight ? 1 : (totalHeight / pageHeight) + 1;
    pageCountLabel->setText(QString("总页数: %1").arg(pageCount));
}

void ImageProcessor::createAction()
{
    openFileAction = new QAction(QIcon("open.png"),"打开",this);
    openFileAction->setShortcut(tr("Ctrl+O"));
    openFileAction->setStatusTip("打开一个文件");
    connect(openFileAction,SIGNAL(triggered()),this,SLOT(showOpenFile()));

    newFileAction = new QAction(QIcon("new.png"),"新建",this);
    newFileAction->setShortcut(tr("Ctrl+N"));
    newFileAction->setStatusTip("新建一个文件");
    connect(newFileAction,SIGNAL(triggered()),this,SLOT(showNewFile()));

    openImageAction = new QAction(QIcon("open.png"),"打开图片",this);
    openImageAction->setShortcut(tr("Ctrl+Shift+O"));
    openImageAction->setStatusTip("打开一张图片");
    connect(openImageAction,SIGNAL(triggered()),this,SLOT(showOpenImage()));

    saveFileAction = new QAction(QIcon("save.png"),"保存",this);
    saveFileAction->setShortcut(tr("Ctrl+S"));
    saveFileAction->setStatusTip("保存当前文件");
    connect(saveFileAction, &QAction::triggered, this, &ImageProcessor::showSaveFile);

    saveAsFileAction = new QAction("另存为",this);
    saveAsFileAction->setShortcut(tr("Ctrl+Shift+S"));
    saveAsFileAction->setStatusTip("另存为TXT文件");
    connect(saveAsFileAction, &QAction::triggered, this, &ImageProcessor::showSaveAsFile);

    exitAction = new QAction("退出",this);
    exitAction->setShortcut(tr("Ctrl+Q"));
    exitAction->setStatusTip("退出程序");
    connect(exitAction,SIGNAL(triggered()),this,SLOT(close()));

    copyAction = new QAction(QIcon("copy.png"),"复制",this);
    copyAction->setShortcut(tr("Ctrl+C"));
    copyAction->setStatusTip("复制");
    connect(copyAction,SIGNAL(triggered()),showWidget->text,SLOT(copy()));

    cutAction = new QAction(QIcon("cut.png"),"剪切",this);
    cutAction->setShortcut(tr("Ctrl+X"));
    cutAction->setStatusTip("剪切");
    connect(cutAction,SIGNAL(triggered()),showWidget->text,SLOT(cut()));

    pasteAction = new QAction(QIcon("paste.png"),"粘贴",this);
    pasteAction->setShortcut(tr("Ctrl+V"));
    pasteAction->setStatusTip("粘贴");
    connect(pasteAction,SIGNAL(triggered()),showWidget->text,SLOT(paste()));

    aboutAction = new QAction("关于",this);
    connect(aboutAction,SIGNAL(triggered()),qApp,SLOT(aboutQt()));

    undoAction = new QAction(QIcon("undo.png"),"撤销",this);
    undoAction->setShortcut(tr("Ctrl+Z"));
    undoAction->setStatusTip("撤销");
    connect(undoAction,SIGNAL(triggered()),showWidget->text,SLOT(undo()));

    redoAction = new QAction(QIcon("redo.png"),"反撤销",this);
    redoAction->setShortcut(tr("Ctrl+Y"));
    redoAction->setStatusTip("反撤销");
    connect(redoAction,SIGNAL(triggered()),showWidget->text,SLOT(redo()));

    printTextAction = new QAction(QIcon("printText.png"),"打印文本",this);
    printTextAction->setShortcut(tr("Ctrl+P"));
    printTextAction->setStatusTip("打印文本");
    connect(printTextAction,SIGNAL(triggered()),this,SLOT(showPrintText()));

    printImageAction = new QAction(QIcon("printImage.png"),"打印图片",this);
    printImageAction->setShortcut(tr("Ctrl+I"));
    printImageAction->setStatusTip("打印图片");
    connect(printImageAction,SIGNAL(triggered()),this,SLOT(showPrintImage()));

    zoomInAction = new QAction(QIcon("zoomin.png"),"放大图片",this);
    zoomInAction->setStatusTip("放大图片");
    connect(zoomInAction,SIGNAL(triggered()),this,SLOT(showZoomIn()));

    zoomOutAction = new QAction(QIcon("zoomout.png"),"缩小图片",this);
    zoomOutAction->setStatusTip("缩小图片");
    connect(zoomOutAction,SIGNAL(triggered()),this,SLOT(showZoomOut()));

    rotate90Action = new QAction(QIcon("rotate90.png"),"旋转90°",this);
    rotate90Action->setStatusTip("旋转90度");
    connect(rotate90Action,SIGNAL(triggered()),this,SLOT(showRotate90()));

    rotate180Action = new QAction(QIcon("rotate180.png"),"旋转180°",this);
    rotate180Action->setStatusTip("旋转180度");
    connect(rotate180Action,SIGNAL(triggered()),this,SLOT(showRotate180()));

    rotate270Action = new QAction(QIcon("rotate270.png"),"旋转270°",this);
    rotate270Action->setStatusTip("旋转270度");
    connect(rotate270Action,SIGNAL(triggered()),this,SLOT(showRotate270()));

    mirrorVerticalAction = new QAction("垂直镜像",this);
    mirrorVerticalAction->setStatusTip("垂直镜像");
    connect(mirrorVerticalAction,SIGNAL(triggered()),this,SLOT(showMirrorVertical()));

    mirrorHorizontalAction= new QAction(QIcon("mirrorHorizontal.png"),"水平镜像",this);
    mirrorHorizontalAction->setStatusTip("水平镜像");
    connect(mirrorHorizontalAction,SIGNAL(triggered()),this,SLOT(showMirrorHorizontal()));
}

void ImageProcessor::createMenus()
{
    fileMenu = menuBar()->addMenu("文件");
    fileMenu->addAction(openFileAction);
    fileMenu->addAction(newFileAction);
    fileMenu->addAction(openImageAction);
    fileMenu->addAction(saveFileAction);
    fileMenu->addAction(saveAsFileAction);
    fileMenu->addAction(exitAction);

    zoomMenu = menuBar()->addMenu("编辑");
    zoomMenu->addAction(copyAction);
    zoomMenu->addAction(cutAction);
    zoomMenu->addAction(pasteAction);
    zoomMenu->addAction(undoAction);
    zoomMenu->addAction(redoAction);
    zoomMenu->addAction(aboutAction);
    zoomMenu->addSeparator();
    zoomMenu->addAction(printTextAction);
    zoomMenu->addAction(printImageAction);

    pictureMenu = menuBar()->addMenu("图片");
    pictureMenu->addAction(zoomInAction);
    pictureMenu->addAction(zoomOutAction);
    pictureMenu->addAction(rotate90Action);
    pictureMenu->addAction(rotate180Action);
    pictureMenu->addAction(rotate270Action);
    pictureMenu->addAction(mirrorVerticalAction);
    pictureMenu->addAction(mirrorHorizontalAction);
}

void ImageProcessor::createToolBars()
{
    fileTool = addToolBar("File");
    fileTool->addAction(openFileAction);
    fileTool->addAction(newFileAction);
    fileTool->addAction(openImageAction);
    fileTool->addAction(saveFileAction);

    zoomTool = addToolBar("Edit");
    zoomTool->addAction(copyAction);
    zoomTool->addAction(cutAction);
    zoomTool->addAction(pasteAction);
    zoomTool->addAction(undoAction);
    zoomTool->addAction(redoAction);
    zoomTool->addAction(printTextAction);
    zoomTool->addAction(printImageAction);

    pictureTool = addToolBar("Picture");
    pictureTool->addAction(zoomInAction);
    pictureTool->addAction(zoomOutAction);
    pictureTool->addAction(rotate90Action);
    pictureTool->addAction(rotate180Action);
    pictureTool->addAction(rotate270Action);
    pictureTool->addAction(mirrorVerticalAction);
    pictureTool->addAction(mirrorHorizontalAction);

    fontToolBar = addToolBar("Font");
    fontToolBar->addWidget(fontLabel1);
    fontToolBar->addWidget(fontComboBox);
    fontToolBar->addWidget(fontLabel2);
    fontToolBar->addWidget(sizeComboBox);
    fontToolBar->addSeparator();
    fontToolBar->addWidget(boldBtn);
    fontToolBar->addWidget(italicBtn);
    fontToolBar->addWidget(underLineBtn);
    fontToolBar->addSeparator();
    fontToolBar->addWidget(colorBtn);
}

void ImageProcessor::loadFile(QString filename)
{
    qDebug()<<"filename:" << filename;
    QFile file(filename);
    if(file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream textStream(&file);
        while(!textStream.atEnd())
        {
            showWidget->text->append(textStream.readLine());
        }
        file.close();
        currentFilePath = filename; // 记录文件路径
        isSaved = true;             // 标记为已保存
        updateStatusBar();          // 加载后更新状态栏
    }
}

void ImageProcessor::mergeFormat(QTextCharFormat fmt)
{
    QTextCursor cursor = showWidget->text->textCursor();
    if(!cursor.hasSelection())
        cursor.select(QTextCursor::WordUnderCursor);
    cursor.mergeCharFormat(fmt);
    showWidget->text->mergeCurrentCharFormat(fmt);
}

void ImageProcessor::showOpenFile()
{
    fileName = QFileDialog::getOpenFileName(this);
    if(!fileName.isEmpty())
    {
        if(showWidget->text->document()->isEmpty())
        {
            loadFile(fileName);
        }
        else
        {
            ImageProcessor* newImgProcessor = new ImageProcessor();
            newImgProcessor->show();
            newImgProcessor->loadFile(fileName);
        }
    }
}

void ImageProcessor::showNewFile()
{
    if(!isSaved && !showWidget->text->document()->isEmpty())
    {
        QMessageBox::StandardButton res = QMessageBox::question(
            this, "提示", "当前文档未保存，是否确定新建？",
            QMessageBox::Yes | QMessageBox::No
        );
        if(res == QMessageBox::No) return;
    }

    // 清空文本和图片
    showWidget->text->clear();
    showWidget->imageLabel->clear();
    img = QImage();
    currentFilePath = "";
    isSaved = false;
    setWindowTitle("Easy Word - 未命名");
    updateStatusBar(); // 重置状态栏
}

void ImageProcessor::showOpenImage()
{
    QString imagePath = QFileDialog::getOpenFileName(this, "打开图片", "",
                        "图片文件 (*.png *.jpg *.jpeg *.bmp *.gif)");
    if (!imagePath.isEmpty())
    {
        if (img.load(imagePath))
        {
            showWidget->imageLabel->setPixmap(QPixmap::fromImage(img));
            setWindowTitle("Easy Word - " + QFileInfo(imagePath).fileName());
        }
        else
        {
            QMessageBox::warning(this, "错误", "无法加载图片文件！");
        }
    }
}

void ImageProcessor::showPrintText()
{
    QPrinter printer;
    QPrintDialog printDialog(&printer,this);
    if(printDialog.exec())
    {
        QTextDocument* doc = showWidget->text->document();
        doc->print(&printer);
    }
}

void ImageProcessor::showPrintImage()
{
    if (img.isNull())
    {
        QMessageBox::information(this, "提示", "没有可打印的图片，请先打开一张图片。");
        return;
    }
    QPrinter printer;
    QPrintDialog printDialog(&printer,this);
    if(printDialog.exec())
    {
        QPainter painter(&printer);
        QRect rect = painter.viewport();
        QSize size = img.size();
        size.scale(rect.size(),Qt::KeepAspectRatio);
        painter.setViewport(rect.x(),rect.y(),size.width(),size.height());
        painter.setWindow(img.rect());
        painter.drawImage(0,0,img);
    }
}

void ImageProcessor::showZoomIn()
{
    if(img.isNull()) return;
    QTransform transform;
    transform.scale(2,2);
    img = img.transformed(transform);
    showWidget->imageLabel->setPixmap(QPixmap::fromImage(img));
}

void ImageProcessor::showZoomOut()
{
    if(img.isNull()) return;
    QTransform transform;
    transform.scale(0.5,0.5);
    img = img.transformed(transform);
    showWidget->imageLabel->setPixmap(QPixmap::fromImage(img));
}

void ImageProcessor::showRotate90()
{
    if(img.isNull()) return;
    QTransform transform;
    transform.rotate(90);
    img = img.transformed(transform);
    showWidget->imageLabel->setPixmap(QPixmap::fromImage(img));
}

void ImageProcessor::showRotate180()
{
    if(img.isNull()) return;
    QTransform transform;
    transform.rotate(180);
    img = img.transformed(transform);
    showWidget->imageLabel->setPixmap(QPixmap::fromImage(img));
}

void ImageProcessor::showRotate270()
{
    if(img.isNull()) return;
    QTransform transform;
    transform.rotate(270);
    img = img.transformed(transform);
    showWidget->imageLabel->setPixmap(QPixmap::fromImage(img));
}

void ImageProcessor::showMirrorVertical()
{
    if(img.isNull()) return;
    img = img.mirrored(false,true);
    showWidget->imageLabel->setPixmap(QPixmap::fromImage(img));
}

void ImageProcessor::showMirrorHorizontal()
{
    if(img.isNull()) return;
    img = img.mirrored(true,false);
    showWidget->imageLabel->setPixmap(QPixmap::fromImage(img));
}


void ImageProcessor::showFontComboBox(QFont comboFont)
{
    QTextCharFormat fmt;
    fmt.setFont(comboFont);
    mergeFormat(fmt);
}

void ImageProcessor::showSizeSpinBox(QString spinValue)
{
    QTextCharFormat fmt;
    fmt.setFontPointSize(spinValue.toFloat());
    showWidget->text->mergeCurrentCharFormat(fmt);
}

void ImageProcessor::showBoldBtn()
{
    QTextCharFormat fmt;
    fmt.setFontWeight(boldBtn->isChecked()?QFont::Bold : QFont::Normal);
    showWidget->text->mergeCurrentCharFormat(fmt);
}

void ImageProcessor::showItalicBtn()
{
    QTextCharFormat fmt;
    fmt.setFontItalic(italicBtn->isChecked());
    showWidget->text->mergeCurrentCharFormat(fmt);
}

void ImageProcessor::showUnderLineBtn()
{
    QTextCharFormat fmt;
    fmt.setFontUnderline(underLineBtn->isChecked());
    showWidget->text->mergeCurrentCharFormat(fmt);
}

void ImageProcessor::showColorBtn()
{
    QColor color = QColorDialog::getColor(Qt::red,this);
    if(color.isValid())
    {
        QTextCharFormat fmt;
        fmt.setForeground(color);
        showWidget->text->mergeCurrentCharFormat(fmt);
    }
}

void ImageProcessor::showCurrentFormatChanged(const QTextCharFormat &fmt)
{
    fontComboBox->setCurrentIndex(fontComboBox->findText(fmt.fontFamily()));
    sizeComboBox->setCurrentIndex(sizeComboBox->findText(QString::number(fmt.fontPointSize())));
    boldBtn->setChecked(fmt.font().bold());
    italicBtn->setChecked(fmt.fontItalic());
    underLineBtn->setChecked(fmt.fontUnderline());
}

void ImageProcessor::showSaveFile()
{
    if(currentFilePath.isEmpty())
    {
        showSaveAsFile(); // 无路径则另存为
    }
    else
    {
        QFile file(currentFilePath);
        if(file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            QTextStream out(&file);
            out << showWidget->text->toPlainText(); // 保存为纯文本（TXT）
            file.close();
            isSaved = true;
            statusBar()->showMessage("保存成功！", 2000);
        }
        else
        {
            QMessageBox::warning(this, "错误", "保存文件失败：" + file.errorString());
        }
    }
}

//另存为TXT文件
void ImageProcessor::showSaveAsFile()
{
    QString savePath = QFileDialog::getSaveFileName(
        this, "另存为TXT文件", "",
        "文本文档 (*.txt);;所有文件 (*.*)"
    );
    if(savePath.isEmpty()) return;

    // 自动补全.txt后缀
    if(!savePath.endsWith(".txt", Qt::CaseInsensitive))
    {
        savePath += ".txt";
    }

    QFile file(savePath);
    if(file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&file);
        out << showWidget->text->toPlainText(); // 保存纯文本
        file.close();
        currentFilePath = savePath;
        isSaved = true;
        setWindowTitle("Easy Word - " + QFileInfo(savePath).fileName());
        statusBar()->showMessage("另存为成功！", 2000);
    }
    else
    {
        QMessageBox::warning(this, "错误", "保存文件失败：" + file.errorString());
    }
}
