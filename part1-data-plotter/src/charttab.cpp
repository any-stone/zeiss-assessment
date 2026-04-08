#include "charttab.h"

#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMargins>
#include <QtCharts/QValueAxis>

ChartTab::ChartTab(QWidget *parent)
    : QWidget(parent), currentIndex(0)
{
    setupUI();
}

void ChartTab::setupUI()
{
    chart = new QChart;
    chart->setTitle("Data Plot");
    chart->legend()->hide();
    chart->setMargins(QMargins(10, 20, 10, 10));

    lineSeries = new QLineSeries(this);
    highlightSeries = new QScatterSeries(this);
    highlightSeries->setMarkerSize(12);
    highlightSeries->setColor(Qt::red);

    chart->addSeries(lineSeries);
    chart->addSeries(highlightSeries);

    QValueAxis *axisX = new QValueAxis;
    axisX->setTitleText("Field #");
    axisX->setRange(1, 6);
    axisX->setTickCount(6);
    axisX->setLabelFormat("%d");

    QValueAxis *axisY = new QValueAxis;
    axisY->setTitleText("Value");
    axisY->setRange(0, 50);
    axisY->setTickCount(6);
    axisY->setLabelFormat("%.1f");

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    lineSeries->attachAxis(axisX);
    lineSeries->attachAxis(axisY);
    highlightSeries->attachAxis(axisX);
    highlightSeries->attachAxis(axisY);

    chartView = new QChartView(chart, this);
    chartView->setRenderHint(QPainter::Antialiasing);

    prevButton = new QPushButton("<< Prev", this);
    nextButton = new QPushButton("Next >>", this);
    valueDisplay = new QLineEdit(this);
    valueDisplay->setReadOnly(true);
    valueDisplay->setPlaceholderText("Select a data point");

    indexLabel = new QLabel("No data", this);
    indexLabel->setAlignment(Qt::AlignCenter);

    QHBoxLayout *navLayout = new QHBoxLayout;
    navLayout->addWidget(prevButton);
    navLayout->addWidget(indexLabel);
    navLayout->addWidget(valueDisplay);
    navLayout->addWidget(nextButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(chartView, 1);
    mainLayout->addLayout(navLayout);

    updateNavigationState();

    connect(prevButton, &QPushButton::clicked, this, &ChartTab::onPrevClicked);
    connect(nextButton, &QPushButton::clicked, this, &ChartTab::onNextClicked);
}

void ChartTab::plotData(const QVector<std::optional<double>> &values)
{
    dataPoints = values;

    lineSeries->clear();
    highlightSeries->clear();

    for (int i = 0; i < values.size(); ++i) {
        if (values[i].has_value())
            lineSeries->append(i + 1, values[i].value());
    }

    currentIndex = 0;
    updateDisplay();
    updateNavigationState();
}

void ChartTab::clearChart()
{
    dataPoints.clear();
    lineSeries->clear();
    highlightSeries->clear();
    currentIndex = 0;
    valueDisplay->clear();
    indexLabel->setText("No data");
    updateNavigationState();
}

void ChartTab::onPrevClicked()
{
    if (currentIndex > 0) {
        --currentIndex;
        updateDisplay();
        updateNavigationState();
    }
}

void ChartTab::onNextClicked()
{
    if (currentIndex < FIELD_COUNT - 1) {
        ++currentIndex;
        updateDisplay();
        updateNavigationState();
    }
}

void ChartTab::updateDisplay()
{
    if (dataPoints.isEmpty()) {
        indexLabel->setText("No data");
        valueDisplay->clear();
        highlightSeries->clear();
        return;
    }

    indexLabel->setText(QString("Field %1").arg(currentIndex + 1));
    highlightSeries->clear();

    if (dataPoints[currentIndex].has_value()) {
        double val = dataPoints[currentIndex].value();
        valueDisplay->setText(QString::number(val));
        highlightSeries->append(currentIndex + 1, val);
    } else {
        valueDisplay->setText("No data");
    }
}

void ChartTab::updateNavigationState()
{
    bool hasData = !dataPoints.isEmpty();
    prevButton->setEnabled(hasData && currentIndex > 0);
    nextButton->setEnabled(hasData && currentIndex < FIELD_COUNT - 1);
}
