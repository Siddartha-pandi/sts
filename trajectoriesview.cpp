#include "trajectoriesview.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>

TrajectoriesView::TrajectoriesView(QWidget *parent)
    : QWidget(parent), backButton(nullptr)
{
    setupUI();
}

TrajectoriesView::~TrajectoriesView()
{
}

void TrajectoriesView::onBackClicked()
{
    emit backRequested();
}

void TrajectoriesView::setupUI()
{
    QVBoxLayout *topLayout = new QVBoxLayout(this);

    // Back button
    backButton = new QPushButton("< Back");
    backButton->setMaximumWidth(100);
    topLayout->addWidget(backButton);

    connect(backButton, &QPushButton::clicked, this, &TrajectoriesView::onBackClicked);

    QHBoxLayout *mainLayout = new QHBoxLayout();

    // Left panel - List widget
    leftListWidget = new QListWidget();
    leftListWidget->addItem("AP");
    leftListWidget->addItem("DE");
    leftListWidget->addItem("G_I");
    leftListWidget->setMaximumWidth(150);

    // Middle panel - Table widget
    QVBoxLayout *middleLayout = new QVBoxLayout();
    QLabel *tubeLabel = new QLabel("Tube");
    middleTableWidget = new QTableWidget();
    middleTableWidget->setColumnCount(1);
    middleTableWidget->setRowCount(7);
    middleTableWidget->setHorizontalHeaderLabels(QStringList() << "Tube");
    middleTableWidget->horizontalHeader()->setVisible(true);

    // Add tube data
    for (int i = 0; i < 7; ++i)
    {
        middleTableWidget->setItem(i, 0, new QTableWidgetItem(QString::number(1001 + i)));
    }

    middleTableWidget->setMaximumWidth(200);
    middleLayout->addWidget(tubeLabel);
    middleLayout->addWidget(middleTableWidget);

    // Right panel - Graphics view for plot
    rightGraphicsView = new QGraphicsView();
    graphicsScene = new QGraphicsScene();
    rightGraphicsView->setScene(graphicsScene);
    rightGraphicsView->setBackgroundBrush(Qt::white);
    graphicsScene->addText("Plot Area");

    // Add all panels to main layout
    mainLayout->addWidget(leftListWidget, 1);
    mainLayout->addLayout(middleLayout, 1);
    mainLayout->addWidget(rightGraphicsView, 3);

    topLayout->addLayout(mainLayout, 1);
    setLayout(topLayout);
}
