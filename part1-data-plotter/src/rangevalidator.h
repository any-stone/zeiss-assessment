#ifndef RANGEVALIDATOR_H
#define RANGEVALIDATOR_H

#include <QDoubleValidator>

// Custom validator: QDoubleValidator marks out-of-range values as Intermediate,
// not Invalid. We override validate() to enforce a hard upper bound at input time.
// Also blocks leading zeros (e.g. "007") and scientific notation.

class RangeValidator : public QDoubleValidator
{
public:
    RangeValidator(double bottom, double top, int decimals, QObject *parent = nullptr)
        : QDoubleValidator(bottom, top, decimals, parent)
    {
        setNotation(QDoubleValidator::StandardNotation);
    }

    State validate(QString &input, int &pos) const override
    {
        if (input.isEmpty())
            return Acceptable;

        if (input.length() > 1 && input.startsWith('0') && input[1] != '.')
            return Invalid;

        State state = QDoubleValidator::validate(input, pos);

        if (state == Intermediate) {
            bool ok;
            double val = input.toDouble(&ok);
            if (ok && val > top())
                return Invalid;
        }
        return state;
    }
};

#endif // RANGEVALIDATOR_H
