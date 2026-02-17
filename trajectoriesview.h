#ifndef TRAJECTORIESVIEW_H
#define TRAJECTORIESVIEW_H

#include <QWidget>
#include <QListWidget>
#include <QTableWidget>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>

class TrajectoriesView : public QWidget
{
    Q_OBJECT

public:
    TrajectoriesView(QWidget *parent = nullptr);
    ~TrajectoriesView();

signals:
    void backRequested();

private slots:
    void onBackClicked();

private:
    void setupUI();

    QPushButton *backButton;
    QListWidget *leftListWidget;
    QTableWidget *middleTableWidget;
    QGraphicsView *rightGraphicsView;
    QGraphicsScene *graphicsScene;
};

#endif // TRAJECTORIESVIEW_H
