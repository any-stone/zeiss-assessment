#ifndef CHARTTAB_H
#define CHARTTAB_H

#include <QWidget>
#include <QVector>
#include <optional>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QScatterSeries>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>

class ChartTab : public QWidget
{
    Q_OBJECT

public:
    explicit ChartTab(QWidget *parent = nullptr);

public slots:
    void plotData(const QVector<std::optional<double>> &values);
    void clearChart();

private slots:
    void onPrevClicked();
    void onNextClicked();

private:
    static const int FIELD_COUNT = 6;

    QChart *chart;
    QChartView *chartView;
    QLineSeries *lineSeries;
    QScatterSeries *highlightSeries;

    QPushButton *prevButton;
    QPushButton *nextButton;
    QLineEdit *valueDisplay;
    QLabel *indexLabel;

    int currentIndex;
    QVector<std::optional<double>> dataPoints;

    void setupUI();
    void updateDisplay();
    void updateNavigationState();
};

#endif // CHARTTAB_H
