#include "mainwindow.h"
#include "inputtab.h"
#include "charttab.h"

#include <QTabWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    tabWidget = new QTabWidget(this);
    inputTab = new InputTab(this);
    chartTab = new ChartTab(this);

    tabWidget->addTab(inputTab, "Input");
    tabWidget->addTab(chartTab, "Chart");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(tabWidget);

    connect(inputTab, &InputTab::plotRequested,
            chartTab, &ChartTab::plotData);
    connect(inputTab, &InputTab::clearRequested,
            chartTab, &ChartTab::clearChart);
}
