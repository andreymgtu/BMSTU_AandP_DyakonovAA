#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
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
    bool r1 = (y >= 0) && ((x - R) * (x - R) + y * y <= R * R);
    bool r2 = (x <= 0 && y <= 0 && x >= -R && y >= -R)
              && ((x + R) * (x + R) + y * y >= R * R);
    return r1 || r2;
}

// Ряд Тейлора для ln(1 - x) (задание 3, вариант 6)
double taylorLn1m(double x, double eps, int &n) {
    double a = -x;          // первый член ряда: -x
    double sum = 0.0;
    int k = 0;
    do {
        sum += a;
        k++;
        a = a * x * k / (k + 1.0);
    } while (fabs(a) >= eps);
    n = k;
    return sum;
}

int main() {
    setlocale(LC_ALL, "RU");
    cout << "Лабораторная работа 3. Вариант 6." << endl;

    cout << "ЗАДАНИЕ 1. Таблица значений функции" << endl;
    double x1, x2, dx;
    cout << "Введите Хнач: ";
    cin >> x1;
    cout << "Введите Хкон: ";
    cin >> x2;
    cout << "Введите шаг dx: ";
    cin >> dx;

    cout << endl << setw(10) << "x" << setw(15) << "y" << endl;
    cout << "------------------------------" << endl;
    for (double x = x1; x <= x2 + 1e-9; x += dx) {
        cout << setw(10) << fixed << setprecision(3) << x
             << setw(15) << setprecision(4) << f(x) << endl;
    }

    cout << endl << "ЗАДАНИЕ 2. Стрельба по мишени" << endl;
    double R;
    cout << "Введите радиус R: ";
    cin >> R;
    srand(time(0));
    cout << fixed << setprecision(2);
    for (int i = 1; i <= 10; i++) {
        double x = (rand() % 2001 - 1000) / 1000.0 * R;
        double y = (rand() % 2001 - 1000) / 1000.0 * R;
        cout << "Выстрел " << setw(2) << i
             << ": X = " << setw(6) << x
             << ", Y = " << setw(6) << y << " - ";
        if (inArea(x, y, R)) {
            cout << "Попадает" << endl;
        } else {
            cout << "Не попадает" << endl;
        }
    }

    cout << endl << "ЗАДАНИЕ 3. Ряд Тейлора для ln(1 - x)" << endl;
    double xn, xk, h, eps;
    cout << "Введите Хнач: ";
    cin >> xn;
    cout << "Введите Хкон: ";
    cin >> xk;
    cout << "Введите шаг dx: ";
    cin >> h;
    cout << "Введите точность eps: ";
    cin >> eps;

    cout << endl << setw(10) << "x" << setw(15) << "ln(1-x)" << setw(10) << "n" << endl;
    cout << "--------------------------------------" << endl;
    for (double x = xn; x <= xk + 1e-9; x += h) {
        if (fabs(x) >= 1.0) {
            cout << setw(10) << fixed << setprecision(3) << x
                 << "   ряд расходится (|x| >= 1)" << endl;
            continue;
        }
        int n;
        double s = taylorLn1m(x, eps, n);
        cout << setw(10) << fixed << setprecision(3) << x
             << setw(15) << setprecision(6) << s
             << setw(10) << n << endl;
    }
    return 0;
}