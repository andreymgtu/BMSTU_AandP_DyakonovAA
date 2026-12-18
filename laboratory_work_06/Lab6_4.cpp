#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QFile fin("lab4_in.txt");
    if (!fin.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream(stdout) << "Не удалось открыть файл lab4_in.txt\n";
        return 1;
    }
    QFile fout("lab4_out.txt");
    if (!fout.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream(stdout) << "Не удалось открыть файл lab4_out.txt\n";
        return 2;
    }

    QTextStream in(&fin);
    QTextStream out(&fout);

    in.readLine();  // комментарий
    int n = 0, amax = 0;
    in >> n >> amax;
    vector<double> a(n);
    for (int i = 0; i < n; ++i) in >> a[i];

    out << "# Исходный массив:\n";
    for (double v : a) out << QString::asprintf("%.3f ", v);
    out << "\n";

    double mn = a[0];
    int first = -1, last = -1;
    for (int i = 0; i < n; ++i) {
        if (a[i] < mn) mn = a[i];
        if (a[i] > 0) {
            if (first == -1) first = i;
            last = i;
        }
    }
    double s = 0.0;
    if (first != -1 && last - first > 1)
        for (int i = first + 1; i < last; ++i) s += a[i];

    vector<double> b;
    for (double v : a) if (fabs(v) < 1e-12) b.push_back(v);
    for (double v : a) if (fabs(v) >= 1e-12) b.push_back(v);

    out << "# Минимальный элемент: " << QString::asprintf("%.3f\n", mn);
    out << "# Сумма между положительными: " << QString::asprintf("%.3f\n", s);
    out << "# После перестановки:\n";
    for (double v : b) out << QString::asprintf("%.3f ", v);
    out << "\n";

    fin.close();
    fout.close();
    return 0;
}