#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "trajectoriesview.h"

#include <QAction>
#include <QApplication>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QKeySequence>
#include <QMenu>
#include <QMessageBox>
#include <QPoint>
#include <QScreen>
#include <QStackedWidget>
#include <QStatusBar>
#include <QStringList>
#include <QTableWidgetItem>
#include <QTextStream>
#include <QMouseEvent>
#include <QEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Adjust window size based on screen geometry
    QScreen *screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->availableGeometry();
    this->setGeometry(screenGeometry);

    ui->tableWidget->horizontalHeader()->setVisible(false);
    ui->tableWidget->setShowGrid(true);
    ui->tableWidget->setGridStyle(Qt::SolidLine);
    ui->tableWidget->setFrameStyle(QFrame::Box | QFrame::Sunken);
    ui->tableWidget->setLineWidth(1);
    ui->tableWidget->setMidLineWidth(0);

    // Create stacked widget for different views
    stackedWidget = new QStackedWidget(this);
    stackedWidget->setGeometry(0, 40, screenGeometry.width(), screenGeometry.height() - 40);
    trajectoriesView = new TrajectoriesView(this);
    stackedWidget->addWidget(trajectoriesView);
    stackedWidget->setVisible(false);

    connect(trajectoriesView, &TrajectoriesView::backRequested, this, &MainWindow::showLeftPanel);

    fileMenu = new QMenu(this);
    actionOpen = fileMenu->addAction(tr("Open"));
    actionClose = fileMenu->addAction(tr("Close"));
    actionOpen->setShortcut(QKeySequence::Open);
    actionClose->setShortcut(QKeySequence::Close);

    connect(actionOpen, &QAction::triggered, this, &MainWindow::handleOpen);
    connect(actionClose, &QAction::triggered, this, &MainWindow::handleClose);

    connect(ui->pushButtoFile, &QPushButton::clicked, this, [this]()
            {
        const QPoint menuPos = ui->pushButtoFile->mapToGlobal(
            QPoint(0, ui->pushButtoFile->height()));
        fileMenu->exec(menuPos); });

    viewMenu = new QMenu(this);
    actionParametricView = viewMenu->addAction(tr("Parametric View"));
    actionEventView = viewMenu->addAction(tr("Event View"));
    actionTrajactoryView = viewMenu->addAction(tr("Trajactory View"));

    connect(actionParametricView, &QAction::triggered, this, &MainWindow::handleParametricView);
    connect(actionEventView, &QAction::triggered, this, &MainWindow::handleEventView);
    connect(actionTrajactoryView, &QAction::triggered, this, &MainWindow::handleTrajactoryView);

    connect(ui->pushButtonView, &QPushButton::clicked, this, [this]()
            {
        const QPoint menuPos = ui->pushButtonView->mapToGlobal(
            QPoint(0, ui->pushButtonView->height()));
        viewMenu->exec(menuPos); });

    printMenu = new QMenu(this);
    actionPrintParametricView = printMenu->addAction(tr("Parametric View"));
    actionPrintEventView = printMenu->addAction(tr("Event View"));
    actionPrintTrajactoryView = printMenu->addAction(tr("Trajactory View"));

    connect(actionPrintParametricView, &QAction::triggered, this, &MainWindow::handleParametricView);
    connect(actionPrintEventView, &QAction::triggered, this, &MainWindow::handleEventView);
    connect(actionPrintTrajactoryView, &QAction::triggered, this, &MainWindow::handleTrajactoryView);

    connect(ui->pushButtonPrint, &QPushButton::clicked, this, [this]()
            {
        const QPoint menuPos = ui->pushButtonPrint->mapToGlobal(
            QPoint(0, ui->pushButtonPrint->height()));
        printMenu->exec(menuPos); });

    // Setup crosshair for columnView_2
    setupCrosshair();
}

void MainWindow::setupCrosshair()
{
    // Create vertical crosshair line - starting at left edge
    verticalLine = new QFrame(ui->columnView_2);
    verticalLine->setFrameShape(QFrame::VLine);
    verticalLine->setFrameShadow(QFrame::Plain);
    verticalLine->setLineWidth(1);
    verticalLine->setStyleSheet("QFrame { color: #00FF00; background-color: #00FF00; border: none; }");
    verticalLine->setFixedWidth(1);
    verticalLine->setAttribute(Qt::WA_TransparentForMouseEvents);
    verticalLine->setGeometry(0, 0, 1, ui->columnView_2->height());
    verticalLine->show();

    // Create horizontal crosshair line - starting at top
    horizontalLine = new QFrame(ui->columnView_2);
    horizontalLine->setFrameShape(QFrame::HLine);
    horizontalLine->setFrameShadow(QFrame::Plain);
    horizontalLine->setLineWidth(1);
    horizontalLine->setStyleSheet("QFrame { color: #00FF00; background-color: #00FF00; border: none; }");
    horizontalLine->setFixedHeight(1);
    horizontalLine->setAttribute(Qt::WA_TransparentForMouseEvents);
    horizontalLine->setGeometry(0, 0, ui->columnView_2->width(), 1);
    horizontalLine->show();

    // Enable mouse tracking on columnView_2
    ui->columnView_2->setMouseTracking(true);
    ui->columnView_2->viewport()->setMouseTracking(true);
    ui->columnView_2->viewport()->installEventFilter(this);
    ui->columnView_2->installEventFilter(this);
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->columnView_2 || obj == ui->columnView_2->viewport())
    {
        if (event->type() == QEvent::MouseMove)
        {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
            QPoint pos = mouseEvent->pos();

            // Map position if event is from viewport
            if (obj == ui->columnView_2->viewport())
            {
                pos = ui->columnView_2->viewport()->mapTo(ui->columnView_2, pos);
            }

            // Update vertical line - centered on cursor
            verticalLine->setGeometry(pos.x(), 0, 1, ui->columnView_2->height());
            verticalLine->show();
            verticalLine->raise();

            // Update horizontal line - centered on cursor
            horizontalLine->setGeometry(0, pos.y(), ui->columnView_2->width(), 1);
            horizontalLine->show();
            horizontalLine->raise();
        }
        else if (event->type() == QEvent::Leave)
        {
            // Hide crosshairs when mouse leaves the widget
            verticalLine->hide();
            horizontalLine->hide();
        }
        else if (event->type() == QEvent::Enter)
        {
            // Ensure crosshairs are ready when entering
            verticalLine->raise();
            horizontalLine->raise();
        }
    }

    return QMainWindow::eventFilter(obj, event);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::handleOpen()
{
    const QString path = QFileDialog::getOpenFileName(
        this,
        tr("Open File"),
        QString(),
        tr("All Files (*.*)"));

    if (path.isEmpty())
    {
        return;
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::critical(
            this,
            tr("Open"),
            tr("Failed to open: %1").arg(path));
        return;
    }

    QTextStream in(&file);
    currentFileContent = in.readAll();
    currentFilePath = path;

    const QFileInfo info(path);
    setWindowTitle(tr("Main window - %1").arg(info.fileName()));
    statusBar()->showMessage(
        tr("Loaded %1 (%2 bytes)").arg(info.fileName()).arg(file.size()),
        4000);
}

void MainWindow::handleClose()
{
    close();
}

void MainWindow::handleParametricView()
{
    showLeftPanel();
    stackedWidget->setVisible(false);
    statusBar()->showMessage(tr("Parametric View selected"), 3000);
}

void MainWindow::handleEventView()
{
    showLeftPanel();
    stackedWidget->setVisible(false);
    statusBar()->showMessage(tr("Event View selected"), 3000);
}

void MainWindow::hideLeftPanel()
{
    ui->label->setVisible(false);
    ui->tableWidget->setVisible(false);
    ui->columnView_2->setVisible(false);
    //ui->line->setVisible(false);
}

void MainWindow::showLeftPanel()
{
    ui->label->setVisible(true);
    ui->tableWidget->setVisible(true);
    ui->columnView_2->setVisible(true);
  //  ui->line->setVisible(true);
    stackedWidget->setVisible(false);
}

void MainWindow::handleTrajactoryView()
{
    hideLeftPanel();
    stackedWidget->setVisible(true);
    stackedWidget->raise();
    stackedWidget->setFocus();
    statusBar()->showMessage(tr("Trajactory View selected"), 3000);
}

void MainWindow::on_MainWindow_iconSizeChanged(const QSize &iconSize)
{
}
