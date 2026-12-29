#pragma once
#include <QString>
class ExpressionEvaluator {
public:
    static double evaluate(const QString &expression, bool degreeMode);
};
