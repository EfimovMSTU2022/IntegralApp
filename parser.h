#ifndef PARSER_H
#define PARSER_H

#include <functional>
#include <string>
#include <map>

using namespace std;

class Parser
{
private:
    //строка с математическим выражение
    string expression;
    //независимая переменная x
    double x;
    //позиция символа, проверяемого в выражении
    size_t pos;
    //таблица соответствия имен функций и их реализации
    map<string, std::function<double(double)>> functions;

public:
    //конструктор парсера (принимает выражение и устанавливает начальную позицию)
    Parser(const string& exp);
    //основной метод для расчета значения выражения при данном x, начинаем с 0 позиции
    double evaluate (double x);

private:
    //метод для возвращения текущего символа (если конец, то конец строки)
    char currentChar();
    //метод для пропуска пробела
    void consumeWhitespace();
    //метод для разбора выражения на уровне + и -
    double parseExpression();
    //метод для разбора на уровне *, / и %
    double term();
    //метод для возврата отдельных частей выражения + проверка на операцию возведения в степень
    double factor();
    //метод обработки возведения в степень
    double power();
    //метод отдельных частей выражения (число (целое или дробное), переменная, функция, выражение в скобках)
    double unary();
    //метод обработки чисел
    double number();
    //метод обработки математических функций
    double function();
};

#endif // PARSER_H
