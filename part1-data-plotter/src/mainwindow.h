#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QTabWidget>
#include "inputtab.h"
#include "charttab.h"

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QTabWidget *tabWidget;
    InputTab *inputTab;
    ChartTab *chartTab;
};

#endif // MAINWINDOW_H
