#include "parser.h"
#include "methods.h"
#include <cmath>
#include <stdexcept>
#include <QDebug>
#include <QMessageBox>

using namespace std;

double solve(string expression, double xUp, double xDown, int method, int epsilon) {
    double (*integralMethod)(string, double, double, size_t) = nullptr;

    double e = 0;

    //определяем точность
    switch (epsilon) {
        case 0: e = 1e-3; break;
        case 1: e = 1e-5; break;
        case 2: e = 1e-7; break;
        case 3: e = 1e-9; break;
    default:
        qDebug() << "Не распознана точность";
    }

    //определяем метод
    switch (method) {
        case 1: integralMethod = methodLeftRectangle; break;
        case 2: integralMethod = methodRightRectangle; break;
        case 3: integralMethod = methodCenterRectangle; break;
        case 4: integralMethod = methodTrapec; break;
        case 5: integralMethod = methodParabol; break;
    default:
        qDebug() << "Не распознан метод";
    }

    int n = 2;
    double currRes = integralMethod(expression, xUp, xDown, n);
    double prevRes = 0.0;

    do {
        prevRes = currRes;
        n *= 2;
        if (n > 99999999) {
            qDebug() << "Достигнуто максимальное значение интервалов";
            break; //если n слишком велико
        }
        currRes = integralMethod(expression, xUp, xDown, n);
    } while (abs(currRes - prevRes) > e);

    return prevRes;
}

double methodLeftRectangle(string expression, double xUp, double xDown, size_t interval)
{
    Parser parser(expression);

    double h = (xUp - xDown)/interval;
    double result = 0;

    for (int i = 0; i < interval; i++) {
        result += parser.evaluate(xDown + i * h);
    }
    result *= h;
    return result;
}

double methodRightRectangle(string expression, double xUp, double xDown, size_t interval)
{
    Parser parser(expression);
    double h = (xUp - xDown)/interval;
    double result = 0;
    for (int i = 1; i <= interval; i++) {
        result += parser.evaluate(xDown + i * h);
    }
    result *= h;
    return result;
}

double methodCenterRectangle(string expression, double xUp, double xDown, size_t interval)
{
    Parser parser(expression);
    double h = (xUp - xDown)/interval;
    double result = 0;
    for (int i = 0; i < interval; i++) {
        double center = xDown + h * (i + 0.5);
        result += parser.evaluate(center);
    }
    result *= h;
    return result;
}

double methodTrapec(string expression, double xUp, double xDown, size_t interval)
{
    Parser parser(expression);
    double h = (xUp - xDown) / interval;
    double result = 0.0;

    result += parser.evaluate(xDown);
    result += parser.evaluate(xUp);
    result /= 2;

    for (size_t i = 1; i < interval; i++) {
        result += parser.evaluate(xDown + i * h);
    }
    result *= h;

    return result;
}

double methodParabol(string expression, double xUp, double xDown, size_t interval)
{
    // Проверяем, чтобы количество интервалов было четным
    if (interval % 2 != 0) {
        throw std::runtime_error("Количество интервалов должно быть четным!");
    }

    Parser parser(expression);
    double h = (xUp - xDown) / interval; // Ширина интервала

    double result = parser.evaluate(xDown) + parser.evaluate(xUp); // Начальные значения

    // Считаем значения функции в нечетных точках (кратные 4)
    for (size_t i = 1; i < interval; i += 2) {
        result += 4 * parser.evaluate(xDown + i * h); // Умножаем на 4 для нечетных индексов
    }

    // Считаем значения функции в четных точках (кратные 2)
    for (size_t i = 2; i < interval; i += 2) {
            result += 2 * parser.evaluate(xDown + i * h); // Умножаем на 2 для четных индексов
    }

    result *= h / 3; // Умножаем на ширину интервала и делим на 3
    return result;
}



double methodRunge(string expression, double xUp, double xDown, size_t interval)
{
   return 0.0;
}

bool validateFunction(string expression, double xDown, double xUp)
{
    Parser parser(expression);

    if (xDown == xUp) {
        return false;
    }

    //проверка на наличие разрывов или бесконечностей внутри интервала
    for (double x = xDown; x <= xUp; x += (xUp - xDown) / 1000) {
        if (isinf(parser.evaluate(x)) || isnan(parser.evaluate(x))) {
            return false;
        }
    }


    double prevRes = 0;
    double currRes = 0;
    for (int n = 10; n <= 10000000; n *= 2) {
        currRes = methodTrapec(expression, xUp, xDown, n);
        if (n > 10 && fabs(currRes - prevRes) < 1e-5) {
            return true;
        }
        prevRes = currRes;
    }
    return false;
}

bool isOddFunction(string expression, double xDown, double xUp)
{
    Parser parser(expression);

    if (xDown == xUp * (-1)) {
        for (double x = xDown; x <= xUp; x += 0.1) {
            if (fabs(parser.evaluate(-x) + parser.evaluate(x)) > 1e-10 ||
                isinf(fabs(parser.evaluate(-x) + parser.evaluate(x))) ||
                isnan(fabs(parser.evaluate(-x) + parser.evaluate(x)))) {

                //проверка на равенство f(-x) и -f(x)
                return false; //если неравенство, функция не нечетная
            }
        }
        return true;
    }
    return false;
}
