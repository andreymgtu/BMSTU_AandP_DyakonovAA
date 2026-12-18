#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <cmath>
#include <iomanip>
using namespace std;

// Вариант 6: z1 = cos a + cos 2a + cos 6a + cos 7a
double z1(double a) {
    return cos(a) + cos(2 * a) + cos(6 * a) + cos(7 * a);
}

// Вариант 6: z2 = 4 cos(a/2) cos(5a/2) cos 4a
double z2(double a) {
    return 4.0 * cos(a / 2.0) * cos(5.0 * a / 2.0) * cos(4.0 * a);
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QFile fin("lab1_in.txt");
    if (!fin.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream(stdout) << "Не удалось открыть файл lab1_in.txt\n";
        return 1;
    }
    QFile fout("lab1_out.txt");
    if (!fout.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream(stdout) << "Не удалось открыть файл lab1_out.txt\n";
        return 2;
    }

    QTextStream in(&fin);
    QTextStream out(&fout);

    QString line = in.readLine();   // строка-комментарий
    line = in.readLine();           // шапка таблицы
    out << "# m z1 z2\n";

    double m;
    while (!in.atEnd()) {
        in >> m;
        out << QString::asprintf("%.4f %.4f %.4f\n", m, z1(m), z2(m));
    }

    fin.close();
    fout.close();
    return 0;
}