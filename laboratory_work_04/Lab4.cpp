#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <iomanip>
using namespace std;

// Заполнение массива случайными числами из диапазона [-5.0; 5.0]
void fillArray(double a[], int n) {
    for (int i = 0; i < n; i++) {
        a[i] = -5.0 + 10.0 * (rand() / (double)RAND_MAX);
    }
}

// Вывод массива на экран
void printArray(const double a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << fixed << setprecision(3) << setw(8) << a[i];
    }
    cout << endl;
}

// Минимальный элемент массива (вариант 6)
double minElement(const double a[], int n) {
    double mn = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] < mn) mn = a[i];
    }
    return mn;
}

// Сумма элементов между первым и последним положительными (вариант 6)
double sumBetweenPositives(const double a[], int n) {
    int first = -1, last = -1;
    for (int i = 0; i < n; i++) {
        if (a[i] > 0) {
            if (first == -1) first = i;
            last = i;
        }
    }
    if (first == -1 || last - first < 2) return 0.0;
    double s = 0.0;
    for (int i = first + 1; i < last; i++) {
        s += a[i];
    }
    return s;
}

// Перестановка: сначала нули, затем остальные элементы (вариант 6)
void zerosFirst(double a[], int n) {
    double b[30];
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (fabs(a[i]) < 1e-12) b[j++] = a[i];
    }
    for (int i = 0; i < n; i++) {
        if (fabs(a[i]) >= 1e-12) b[j++] = a[i];
    }
    for (int i = 0; i < n; i++) {
        a[i] = b[i];
    }
}

int main() {
    setlocale(LC_ALL, "RU");
    srand(time(NULL));
    cout << "Лабораторная работа 4. Вариант 6." << endl;

    // Задание 1 — обработка массива по методическим указаниям
    int n;
    cout << "ЗАДАНИЕ 1" << endl;
    cout << "Количество элементов массива (N<=30): ";
    cin >> n;
    if (n > 30) n = 30;
    else if (n < 5) n = 5;

    double amax;
    cout << "Пороговое значение Amax: ";
    cin >> amax;

    double mas[30];
    fillArray(mas, n);
    cout << "Начальное состояние" << endl;
    printArray(mas, n);

    double asum = 0.0;
    for (int i = 0; i < n; i++) {
        if (fabs(mas[i]) < 1.0) asum += mas[i];
        if (fabs(mas[i]) > amax) mas[i] = 0.0;
    }

    double max1 = fabs(mas[0]);
    double max2 = fabs(mas[0]);
    for (int i = 1; i < n; i++) {
        if (fabs(mas[i]) > max1) {
            max2 = max1;
            max1 = fabs(mas[i]);
        } else if (fabs(mas[i]) > max2) {
            max2 = fabs(mas[i]);
        }
    }

    int j = 0;
    for (int i = 0; i < n; i++) {
        if (fabs(mas[i]) > 1e-12) {
            mas[j] = mas[i];
            j++;
        }
    }
    for (int i = j; i < n; i++) {
        mas[i] = 0.0;
    }

    cout << "Конечное состояние" << endl;
    printArray(mas, n);
    cout << "max1 = " << fixed << setprecision(3) << max1
         << ", max2 = " << max2
         << ", sum = " << asum << endl;

    // Задание 2 — вариант 6
    int m;
    cout << endl << "ЗАДАНИЕ 2. Вариант 6" << endl;
    cout << "Количество элементов массива: ";
    cin >> m;
    double a[30];
    cout << "Введите элементы массива: ";
    for (int i = 0; i < m; i++) {
        cin >> a[i];
    }

    cout << "Минимальный элемент массива: "
         << fixed << setprecision(3) << minElement(a, m) << endl;
    cout << "Сумма элементов между первым и последним положительными: "
         << sumBetweenPositives(a, m) << endl;

    zerosFirst(a, m);
    cout << "Преобразованный массив: ";
    printArray(a, m);
    return 0;
}