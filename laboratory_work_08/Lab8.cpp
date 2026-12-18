#include <QCoreApplication>
#include <QTextStream>
#include <QString>
#include <vector>
#include <string>
#include <chrono>
#include <random>
#include <algorithm>
#include <cmath>
using namespace std;

// ---------- Задание 1: рекурсивные вычисления ----------
long long factorial(int n) {
    if (n <= 1) return 1;                  // базовый случай
    return n * factorial(n - 1);           // рекурсивный случай
}

int digitSum(long long x) {
    if (x < 10) return (int)x;             // база: одна цифра
    return (int)(x % 10) + digitSum(x / 10);
}

// ---------- Задание 2: Ханойские башни ----------
int g_moves = 0;
void hanoi(int n, int from, int to, int via) {
    if (n == 0) return;
    hanoi(n - 1, from, via, to);
    ++g_moves;
    hanoi(n - 1, via, to, from);
}

// ---------- Задание 3: быстрая сортировка и сортировка выбором ----------
long long g_cmp = 0;

int partitionLomuto(vector<int> &a, int l, int r) {
    int pivot = a[r];
    int i = l - 1;
    for (int j = l; j < r; ++j) {
        ++g_cmp;
        if (a[j] <= pivot) swap(a[++i], a[j]);
    }
    swap(a[i + 1], a[r]);
    return i + 1;
}

void quickSort(vector<int> &a, int l, int r) {
    if (l >= r) return;
    int p = partitionLomuto(a, l, r);
    quickSort(a, l, p - 1);
    quickSort(a, p + 1, r);
}

void selectionSort(vector<int> &a) {
    int n = (int)a.size();
    for (int i = 0; i < n - 1; ++i) {
        int mn = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[mn]) mn = j;
        swap(a[i], a[mn]);
    }
}

// ---------- Задание 4*: перестановки ----------
long long g_perm = 0;
void permute(string s, int i, QTextStream &out) {
    if (i == (int)s.size() - 1) { out << QString::fromStdString(s) << " "; ++g_perm; return; }
    for (int k = i; k < (int)s.size(); ++k) {
        swap(s[i], s[k]);
        permute(s, i + 1, out);
        swap(s[i], s[k]);
    }
}

// ---------- Задание 5*: Фибоначчи ----------
long long fibNaive(int n) {
    if (n <= 2) return 1;
    return fibNaive(n - 1) + fibNaive(n - 2);
}

vector<long long> memo(60, -1);
long long fibMemo(int n) {
    if (n <= 2) return 1;
    if (memo[n] != -1) return memo[n];
    return memo[n] = fibMemo(n - 1) + fibMemo(n - 2);
}

// ---------- Вариант 6: перевод в систему счисления и обратно ----------
// Рекурсивный вывод числа n в системе счисления base (2..16)
void printInBase(long long n, int base, QTextStream &out) {
    if (n == 0) return;
    printInBase(n / base, base, out);
    int d = (int)(n % base);
    out << (d < 10 ? QChar('0' + d) : QChar('A' + d - 10));
}

// Обратный перевод: строка в системе base -> число (цикл, для проверки)
long long fromBase(const QString &s, int base) {
    long long r = 0;
    for (QChar ch : s) {
        int d = (ch >= '0' && ch <= '9') ? ch.unicode() - '0' : ch.toUpper().unicode() - 'A' + 10;
        r = r * base + d;
    }
    return r;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QTextStream out(stdout);
    out << "Лабораторная работа 8. Вариант 6.\n";

    // Задание 1
    out << "\nЗАДАНИЕ 1\n";
    for (int n : {0, 1, 5, 10, 20})
        out << QString::asprintf("factorial(%d) = %lld\n", n, factorial(n));
    out << QString::asprintf("digitSum(5237) = %d\n", digitSum(5237));
    out << QString::asprintf("digitSum(1000000) = %d\n", digitSum(1000000));

    // Задание 2
    out << "\nЗАДАНИЕ 2\n";
    for (int n : {1, 2, 3, 4}) {
        g_moves = 0;
        hanoi(n, 1, 3, 2);
        out << QString::asprintf("n = %d: ходов %d, ожидается %lld\n",
                                 n, g_moves, (1LL << n) - 1);
    }

    // Задание 3
    out << "\nЗАДАНИЕ 3\n";
    mt19937 gen(19937);
    uniform_int_distribution<int> dist(0, 1000000);
    for (int n : {1000, 5000, 20000}) {
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = dist(gen);
        vector<int> b = a;
        auto t1 = chrono::steady_clock::now();
        quickSort(a, 0, n - 1);
        auto t2 = chrono::steady_clock::now();
        auto t3 = chrono::steady_clock::now();
        selectionSort(b);
        auto t4 = chrono::steady_clock::now();
        double tq = chrono::duration<double, milli>(t2 - t1).count();
        double ts = chrono::duration<double, milli>(t4 - t3).count();
        out << QString::asprintf("n = %6d: quick %8.2f мс, выбором %8.2f мс, ускорение %.1f\n",
                                 n, tq, ts, ts / tq);
    }

    // Задание 4*
    out << "\nЗАДАНИЕ 4*\n";
    g_perm = 0;
    permute("abc", 0, out);
    out << QString::asprintf("\nвсего перестановок: %lld\n", g_perm);

    // Задание 5*
    out << "\nЗАДАНИЕ 5*\n";
    auto f1 = chrono::steady_clock::now();
    long long v40 = fibNaive(40);
    auto f2 = chrono::steady_clock::now();
    long long v50 = fibMemo(50);
    auto f3 = chrono::steady_clock::now();
    out << QString::asprintf("fib(40) наивно: %lld за %.1f мс\n", v40,
                             chrono::duration<double, milli>(f2 - f1).count());
    out << QString::asprintf("fib(50) с мемоизацией: %lld за %.3f мс\n", v50,
                             chrono::duration<double, milli>(f3 - f2).count());

    // Вариант 6
    out << "\nЗАДАНИЕ ПО ВАРИАНТУ 6\n";
    for (int base : {2, 8, 16}) {
        for (long long n : {255LL, 4095LL}) {
            out << QString::asprintf("%lld в системе %d = ", n, base);
            printInBase(n, base, out);
            out << "\n";
        }
    }
    out << "Обратный перевод строки FF (16): " << fromBase("FF", 16) << "\n";
    out << "Обратный перевод строки 11111111 (2): " << fromBase("11111111", 2) << "\n";
    return 0;
}