#ifndef METHODS_H
#define METHODS_H

#include <string>

using namespace std;
//функция вычисления интеграла с заданными точностью и методом
double solve(string expression, double xUp, double xDown, int method, int epsilon);
//функция "метод левых прямоугольников"
double methodLeftRectangle (string expression, double xUp, double xDown, size_t interval);
//функция "метод правых прямоугольников"
double methodRightRectangle (string expression, double xUp, double xDown, size_t interval);
//функция "метод центральных прямоугольников"
double methodCenterRectangle (string expression, double xUp, double xDown, size_t interval);
//функция "метод трапеций"
double methodTrapec (string expression, double xUp, double xDown, size_t interval);
//функция "метод парабол (Симпсона)"
double methodParabol (string expression, double xUp, double xDown, size_t interval);
//функция "метод Рунге-Кутты"
double methodRunge (string expression, double xUp, double xDown, size_t interval);
//функция проверки сходимости интеграла (определенность математической функции на заданном интервале,
//отсутсвие точек разрыва и стремления к бесконечности)
bool validateFunction(string expression, double xDown, double xUp);
//функция определения четности/нечетности математической функции
//(если нечетная с симметричными интервалами, то интеграл равен нулю)
bool isOddFunction(string expression, double xDown, double xUp);

#endif // METHODS_H
