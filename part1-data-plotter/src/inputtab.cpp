#include "inputtab.h"
#include "rangevalidator.h"

#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>

InputTab::InputTab(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void InputTab::setupUI()
{
    QFormLayout *formLayout = new QFormLayout;

    for (int i = 0; i < FIELD_COUNT; ++i) {
        inputFields[i] = new QLineEdit(this);
        inputFields[i]->setValidator(new RangeValidator(0.0, 50.0, 2, this));
        inputFields[i]->setPlaceholderText("0 - 50");
        formLayout->addRow(QString("Field %1:").arg(i + 1), inputFields[i]);

        connect(inputFields[i], &QLineEdit::editingFinished, this, [this, i]() {
            clampField(inputFields[i]);
        });
    }

    plotButton = new QPushButton("Plot", this);
    clearButton = new QPushButton("Clear", this);

    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(plotButton);
    buttonLayout->addWidget(clearButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addStretch();

    connect(plotButton, &QPushButton::clicked, this, [this]() {
        for (int i = 0; i < FIELD_COUNT; ++i)
            clampField(inputFields[i]);
        emit plotRequested(getValues());
    });

    connect(clearButton, &QPushButton::clicked, this, [this]() {
        clearFields();
        emit clearRequested();
    });
}

QVector<std::optional<double>> InputTab::getValues() const
{
    QVector<std::optional<double>> values;
    values.reserve(FIELD_COUNT);
    for (int i = 0; i < FIELD_COUNT; ++i) {
        const QString text = inputFields[i]->text().trimmed();
        if (text.isEmpty())
            values.append(std::nullopt);
        else
            values.append(text.toDouble());
    }
    return values;
}

void InputTab::clearFields()
{
    for (int i = 0; i < FIELD_COUNT; ++i) {
        inputFields[i]->clear();
    }
}

void InputTab::clampField(QLineEdit *field)
{
    const QString text = field->text().trimmed();
    if (text.isEmpty())
        return;
    bool ok;
    double value = text.toDouble(&ok);
    if (!ok || value < 0.0)
        value = 0.0;
    else if (value > 50.0)
        value = 50.0;
    field->setText(QString::number(value));
}

