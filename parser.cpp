#include "parser.h"
#include <cmath>
#include <stdexcept>


//конструктор парсера (принимает выражение и устанавливает начальную позицию)
Parser::Parser(const string& exp) : expression(exp), pos(0) {
    //инициализация функций
    functions["sin"] = [](double x) { return sin(x); };
    functions["cos"] = [](double x) { return cos(x); };
    functions["tg"] = [](double x) { return tan(x); };
    functions["ctg"] = [](double x) { return 1.0/tan(x); };
    functions["arcsin"] = [](double x) { return asin(x); };
    functions["arccos"] = [](double x) { return acos(x); };
    functions["arctg"] = [](double x) { return atan(x); };
    functions["arcctg"] = [](double x) { return M_PI / 2 - atan(x); };
    functions["ln"] = [](double x) { return log(x); };
    functions["lg"] = [](double x) { return log10(x); };
    //log с произвольным основанием обрабатывается отдельно
    //с помощью функций можно вернуть значение некоторых констант (в вызове передается 0)
    functions["pi"] = [](double) { return M_PI; };
    functions["exp"] = [](double) { return std::exp(1); };
}

//основной метод для расчета значения выражения при данном x, начинаем с 0 позиции
double Parser::evaluate (double x) {
    this->x = x;
    pos = 0;
    return parseExpression();
}

//метод для возвращения текущего символа (если конец, то конец строки)
char Parser::currentChar()
{
    //если позиция меньше размера выражения, то вернуть символ, иначе конец
    return pos < expression.size() ? expression[pos] : '\0';
}

//метод для пропуска пробела
void Parser::consumeWhitespace()
{
    //пока встречен пробел => переходим на следующую позицию (не замечаем пробелы)
    while (isspace(currentChar())) {
        ++pos;
    }
}

//метод для разбора выражения на уровне + и -
double Parser::parseExpression()
{
    //получение первого операнда
    double result = term();
    while (true) {
        consumeWhitespace();
        //потенциальный математический оператор
        char op = currentChar();
        //если оператор, то выполняем действие
        if (op == '+' || op == '-') {
            ++pos;
            //получение второго операнда
            double rhs = term();
            result = (op == '+') ? result + rhs : result - rhs;
        } else {
            break;
        }
    }
    //возвращаем результат суммы или разности двух операндов
    return result;
}

//метод для разбора на уровне *, / и %
double Parser::term()
{
    //получение первого операнда
    double result = factor();
    while (true) {
        consumeWhitespace();
        //потенциальный математический оператор
        char op = currentChar();
        //если оператор, то выполняем действие
        if (op == '*' || op == '/' || op == '%') {
            ++pos;
            //получение второго операнда
            double rhs = factor();
            if (op == '*') { result *= rhs; }
            else if (op == '/') { result /= rhs; }
            else if (op == '%') { result = fmod(result, rhs);}
        } else {
            break;
        }
    }
    //возвращаем результат произведения, частного и mod двух операндов
    return result;
}

//метод для возврата отдельных частей выражения + проверка на операцию возведения в степень
double Parser::factor()
{
    double result = power();
    return result;
}

//метод обработки возведения в степень
double Parser::power()
{
    //потенциальное основание степени
    double result = unary();
    while (true) {
        consumeWhitespace();
        //если встречен ^
        if (currentChar() == '^') {
            ++pos;
            //парсинг показателя степени
            double exponent = unary();
            result = pow(result, exponent);
            //иначе выходим
        } else {
            break;
        }
    }
    //возвращаем результат возведения в степень
    return result;
}


//метод отдельных частей выражения (число (целое или дробное), переменная, функция, выражение в скобках)
double Parser::unary()
{
    consumeWhitespace();
    //если минус => отрицательный элемент выражения
    if (currentChar() == '-') {
        ++pos;
        return -unary();
    }
    //если плюс => положительный элемент выражения
    if (currentChar() == '+') {
        ++pos;
        return unary();
    }
    //если модуль открыт
    if (currentChar() == '|') {
        ++pos;
        //парсинг выражения под модулем
        double value = parseExpression();
        //если модуль закрыт
        if (currentChar() == '|') {
            ++pos;
            //возвращаем значение по модулю
            return fabs(value);
        } else {
            throw runtime_error("Отсутствует закрывающая черта модуля.");
        }
    }

    //если текущий символ - число или точка => обработать число
    if (isdigit(currentChar()) || currentChar() == '.') {
        return number();
    }
    //если переменная => значение x
    if (currentChar() == 'x') {                  //сначала проверяем символ x,
        ++pos;                                  //а не все символы, потому что
        return x;                              //символ x не должен попасть в
    }                                         //обработчик функций. Иначе будет ошибка
    //если буква => функция                  //неизвестной функции
    if (isalpha(currentChar())) {
        return function();
    }
    //если скобка => парсинг выражения в скобках
    if (currentChar() == '(') {
        ++pos;
        double result = parseExpression();
        if (currentChar() == ')') {
            ++pos;
        } else {
            throw runtime_error("Пропущена закрывающая скобка");
        }
        return result;
    }

    throw runtime_error("Встречен неизвестный символ");
}

//метод обработки чисел
double Parser::number()
{
    double result = 0;
    //пока следующий символ - число
    while (isdigit(currentChar())) {
        result = result * 10 + (currentChar() - '0');
        ++pos;
    }
    //если точка => обрабатываем дробную часть
    if (currentChar() == '.') {
        ++pos;
        double fraction = 1;
        while (isdigit(currentChar())) {
            fraction /= 10;
            result += (currentChar() - '0') * fraction;
            ++pos;
        }
    }
    //возвращаем число целиком
    return result;
}

//метод обработки математических функций
double Parser::function()
{
    string funcName;
    //пока буква => записываем имя функции
    while (isalpha(currentChar())) {
        funcName += currentChar();
        ++pos;
    }
    consumeWhitespace();
    //если скобка открыта
    if (currentChar() == '(') {
        ++pos;
        //отдельная обработка логарифма с произвольным основанием
        if (funcName == "log") {
            //парсинг выражения в скобках логарифма
            double base = parseExpression();
            //если запятая
            if (currentChar() == ',') {
                ++pos;
                //парсинг подлогарифмического выражения
                double value  = parseExpression();
                //если скобка закрыта
                if (currentChar() == ')') {
                    ++pos;
                    //возвращаем значение логарифма
                    return log(value) / log(base);
                } else {
                    throw runtime_error("Пропущена закрывающая скобка функции");
                }
            }
            //если не log => проверяем sqrt
        } else if (funcName == "sqrt") {
            //парсинг выражения в скобках корня
            double base = parseExpression();
            //если запятая
            if (currentChar() == ',') {
                ++pos;
                //парсинг подкоренного выражения
                double value = parseExpression();
                //если скобка закрыта
                if (currentChar() == ')') {
                    ++pos;
                    if (fmod(base, 2) != 0) {
                        return (value < 0) ? -pow(-value, 1.0/base) : pow(value, 1.0/base);
                    }
                    //возвращаем значение корня
                    return pow(value, 1.0/base);
                } else {
                    throw runtime_error("Пропущена закрывающая скобка функции");
                }
                //если запятая не встречена
            } else {
                if (currentChar() == ')') {
                    ++pos;
                    return sqrt(base);
                } else {
                    throw runtime_error("Пропущена закрывающая скобка функции");
                }
            }
        }
        //если не log и не sqrt => ищем функцию в таблице по ключу - имени
        else if (functions.find(funcName) != functions.end()) {
            //парсинг аргумента функции
            double arg = parseExpression();
            //если скобка закрыта
            if (currentChar() == ')') {
                ++pos;
                //передаем аргумент в найденную функцию и возвращаем значение
                return functions[funcName](arg);
            } else {
                throw runtime_error("Пропущена закрывающая скобка функции");
            }
        }
        //если скобка не открыта и в таблице найдена функция => константа
    } else if (functions.find(funcName) != functions.end()) {
        //если введена константа (то есть функция без аргумента), то подаем аргумент 0
        return functions[funcName](0);
    }
    throw runtime_error("Неизвестная функция: " + funcName);
}




