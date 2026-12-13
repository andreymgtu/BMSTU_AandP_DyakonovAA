#include <iostream>
#include <cmath>
#include <clocale>
#include <iomanip>
using namespace std;

// Кусочно-заданная функция (задание 1, вариант 6)
double f(double x) {
    if (x >= -8 && x <= -5) {
        return -3;
    } else if (x > -5 && x < -3) {
        return 1.5 * x + 4.5;
    } else if (x >= -3 && x <= 3) {
        return sqrt(9 - x * x);
    } else if (x > 3 && x <= 8) {
        return 0.6 * x - 1.8;
    } else if (x > 8 && x <= 10) {
        return 3;
    }
    return 0;
}

// Попадание точки в заштрихованную область (задание 2, вариант 6)
bool inArea(double x, double y, double R) {
    // верхний полукруг радиуса R с центром (R; 0)
    bool r1 = (y >= 0) && ((x - R) * (x - R) + y * y <= R * R);
    // квадрат [-R; 0] x [-R; 0] без четверти круга с центром (-R; 0)
    bool r2 = (x <= 0 && y <= 0 && x >= -R && y >= -R)
              && ((x + R) * (x + R) + y * y >= R * R);
    return r1 || r2;
}

int main() {
    setlocale(LC_ALL, "RU");
    cout << "Лабораторная работа 2. Вариант 6." << endl;

    cout << "ЗАДАНИЕ 1. Вычисление значения функции" << endl;
    double x;
    cout << "Введите значение x: ";
    cin >> x;
    if (x < -8 || x > 10) {
        cout << "Введенное значение x не принадлежит области определения." << endl;
    } else {
        cout << fixed << setprecision(4);
        cout << "y = " << f(x) << endl;
    }

    cout << endl << "ЗАДАНИЕ 2. Попадание точки в область" << endl;
    double R, a, b;
    cout << "Введите радиус R: ";
    cin >> R;
    cout << "Введите координаты точки x, y: ";
    cin >> a >> b;
    if (inArea(a, b, R)) {
        cout << "Точка попадает в заштрихованную область." << endl;
    } else {
        cout << "Точка не попадает в заштрихованную область." << endl;
    }
    return 0;
}