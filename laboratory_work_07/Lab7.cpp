#include <QCoreApplication>
#include <QTextStream>
#include <QString>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>
#include <cmath>
using namespace std;

long long g_cmp = 0;   // счётчик сравнений
long long g_swp = 0;   // счётчик обменов

// Пузырьковая сортировка с флагом обмена
void bubbleSort(vector<int> &a) {
    int n = (int)a.size();
    bool swapped = true;
    for (int i = 0; i < n - 1 && swapped; ++i) {
        swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            ++g_cmp;
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                ++g_swp;
                swapped = true;
            }
        }
    }
}

// Шейкерная сортировка (вариант 6): пузырёк с чередующимся направлением проходов
void shakerSort(vector<int> &a) {
    int left = 0, right = (int)a.size() - 1;
    while (left < right) {
        for (int j = left; j < right; ++j) {
            ++g_cmp;
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                ++g_swp;
            }
        }
        --right;
        for (int j = right; j > left; --j) {
            ++g_cmp;
            if (a[j - 1] > a[j]) {
                swap(a[j - 1], a[j]);
                ++g_swp;
            }
        }
        ++left;
    }
}

// Сортировка выбором — для сравнения
void selectionSort(vector<int> &a) {
    int n = (int)a.size();
    for (int i = 0; i < n - 1; ++i) {
        int mn = i;
        for (int j = i + 1; j < n; ++j) {
            ++g_cmp;
            if (a[j] < a[mn]) mn = j;
        }
        if (mn != i) {
            swap(a[i], a[mn]);
            ++g_swp;
        }
    }
}

bool isSorted(const vector<int> &a) {
    for (size_t i = 1; i < a.size(); ++i)
        if (a[i - 1] > a[i]) return false;
    return true;
}

vector<int> makeRandom(int n, mt19937 &gen) {
    uniform_int_distribution<int> dist(0, 100000);
    vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = dist(gen);
    return a;
}

// Почти отсортированный массив: верно всё, кроме 1 % переставленных элементов
vector<int> makeAlmostSorted(int n, mt19937 &gen) {
    vector<int> a = makeRandom(n, gen);
    sort(a.begin(), a.end());
    uniform_int_distribution<int> pos(0, n - 1);
    for (int k = 0; k < n / 100; ++k) {
        int i = pos(gen), j = pos(gen);
        swap(a[i], a[j]);
    }
    return a;
}

double measure(void (*sortFn)(vector<int> &), const vector<int> &src, bool &ok) {
    vector<int> a = src;
    g_cmp = 0;
    g_swp = 0;
    auto t1 = chrono::steady_clock::now();
    sortFn(a);
    auto t2 = chrono::steady_clock::now();
    ok = isSorted(a);
    return chrono::duration<double, milli>(t2 - t1).count();
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QTextStream out(stdout);
    out << "Лабораторная работа 7. Вариант 6.\n\n";

    mt19937 gen(19937);
    vector<int> sizes = {1000, 5000, 20000, 50000};

    out << "Таблица 1. Случайные массивы, среднее время за 5 прогонов, мс\n";
    out << QString::asprintf("%8s | %10s | %10s | %11s\n", "n", "шейкер", "пузырёк", "выбором");
    for (int n : sizes) {
        vector<int> src = makeRandom(n, gen);
        double t1 = 0, t2 = 0, t3 = 0;
        bool ok = true;
        for (int r = 0; r < 5; ++r) {
            t1 += measure(shakerSort, src, ok);
            t2 += measure(bubbleSort, src, ok);
            t3 += measure(selectionSort, src, ok);
        }
        out << QString::asprintf("%8d | %10.2f | %10.2f | %11.2f\n", n, t1 / 5, t2 / 5, t3 / 5);
    }

    out << "\nТаблица 2. Почти отсортированные массивы (1 % перестановок), мс\n";
    out << QString::asprintf("%8s | %10s | %10s | %11s\n", "n", "шейкер", "пузырёк", "выбором");
    for (int n : sizes) {
        vector<int> src = makeAlmostSorted(n, gen);
        double t1 = 0, t2 = 0, t3 = 0;
        bool ok = true;
        for (int r = 0; r < 5; ++r) {
            t1 += measure(shakerSort, src, ok);
            t2 += measure(bubbleSort, src, ok);
            t3 += measure(selectionSort, src, ok);
        }
        out << QString::asprintf("%8d | %10.2f | %10.2f | %11.2f\n", n, t1 / 5, t2 / 5, t3 / 5);
    }

    out << "\nТаблица 3. Счётчики сравнений и обменов для n = 1000\n";
    vector<int> src = makeRandom(1000, gen);
    bool ok = true;
    g_cmp = 0; g_swp = 0; shakerSort(src);
    out << QString::asprintf("шейкер   : сравнений %lld, обменов %lld\n", g_cmp, g_swp);
    g_cmp = 0; g_swp = 0; bubbleSort(src);
    out << QString::asprintf("пузырёк  : сравнений %lld, обменов %lld\n", g_cmp, g_swp);
    out << QString::asprintf("отсортировано: %s\n", ok ? "да" : "нет");

    return 0;
}