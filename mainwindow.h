#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QLabel>
#include <QFrame>

QT_BEGIN_NAMESPACE
namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

class QMenu;
class QAction;
class QStackedWidget;
class TrajectoriesView;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_MainWindow_iconSizeChanged(const QSize &iconSize);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private:
    void handleOpen();
    void handleClose();
    void handleParametricView();
    void handleEventView();
    void handleTrajactoryView();
    void showLeftPanel();
    void hideLeftPanel();
    void setupCrosshair();

    Ui::MainWindow *ui;
    QMenu *fileMenu = nullptr;
    QAction *actionOpen = nullptr;
    QAction *actionClose = nullptr;
    QMenu *viewMenu = nullptr;
    QAction *actionParametricView = nullptr;
    QAction *actionEventView = nullptr;
    QAction *actionTrajactoryView = nullptr;
    QMenu *printMenu = nullptr;
    QAction *actionPrintParametricView = nullptr;
    QAction *actionPrintEventView = nullptr;
    QAction *actionPrintTrajactoryView = nullptr;
    QString currentFilePath;
    QString currentFileContent;
    QStackedWidget *stackedWidget = nullptr;
    TrajectoriesView *trajectoriesView = nullptr;

    // Crosshair members
    QFrame *verticalLine = nullptr;
    QFrame *horizontalLine = nullptr;
};
#endif // MAINWINDOW_H
