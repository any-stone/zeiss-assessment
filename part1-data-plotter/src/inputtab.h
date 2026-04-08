#ifndef INPUTTAB_H
#define INPUTTAB_H

#include <QWidget>
#include <QVector>
#include <optional>
#include <QLineEdit>
#include <QPushButton>

class InputTab : public QWidget
{
    Q_OBJECT

public:
    explicit InputTab(QWidget *parent = nullptr);
    static const int FIELD_COUNT = 6;

signals:
    void plotRequested(const QVector<std::optional<double>> &values);
    void clearRequested();

private:
    QLineEdit *inputFields[FIELD_COUNT];
    QPushButton *plotButton;
    QPushButton *clearButton;

    void setupUI();
    void clampField(QLineEdit *field);
    QVector<std::optional<double>> getValues() const;
    void clearFields();
};

#endif // INPUTTAB_H
