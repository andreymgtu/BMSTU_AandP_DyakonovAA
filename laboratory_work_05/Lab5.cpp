#include <QCoreApplication>
#include <QTextStream>
#include <QRandomGenerator>
#include <vector>
#include <cmath>
#include <iomanip>
using namespace std;

typedef vector<vector<double>> Matrix;

// Формирование матрицы случайными числами
Matrix MakeMatr(int n, double lo, double hi) {
    Matrix m(n, vector<double>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            m[i][j] = lo + (hi - lo) * QRandomGenerator::global()->generateDouble();
    return m;
}

// Вывод матрицы
void PrintMatr(const Matrix &m, QTextStream &out) {
    for (const auto &row : m) {
        for (double v : row)
            out << QString::asprintf("%10.3f", v);
        out << "\n";
    }
}

// Среднее значение и дисперсия по всем элементам
void MidlDisp(const Matrix &m, double &midl, double &disp) {
    int n = (int)m.size();
    double s = 0.0;
    for (const auto &row : m)
        for (double v : row) s += v;
    midl = s / (n * n);
    double d = 0.0;
    for (const auto &row : m)
        for (double v : row) d += (v - midl) * (v - midl);
    disp = d / (n * n - 1);
}

// Замена элементов, отклонение которых от среднего больше сигмы
void CorrectMatr(Matrix &m, double midl, double sigma) {
    for (auto &row : m)
        for (double &v : row)
            if (std::fabs(v - midl) > sigma) v = midl;
}

// Суммы элементов строк, содержащих хотя бы один отрицательный элемент (вариант 6)
vector<double> SumsOfRowsWithNegative(const Matrix &m) {
    vector<double> res;
    for (const auto &row : m) {
        bool hasNeg = false;
        double s = 0.0;
        for (double v : row) {
            if (v < 0) hasNeg = true;
            s += v;
        }
        if (hasNeg) res.push_back(s);
    }
    return res;
}

// Седловые точки: минимальный в строке и максимальный в столбце (вариант 6)
void SaddlePoints(const Matrix &m, QTextStream &out) {
    int n = (int)m.size(), c = (int)m[0].size();
    vector<vector<double>> rows(n), cols(c);
    for (int i = 0; i < n; ++i) {
        vector<double> r = m[i];
        rows[i] = r;
    }
    for (int j = 0; j < c; ++j) {
        for (int i = 0; i < n; ++i) cols[j].push_back(m[i][j]);
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < c; ++j) {
            double rmin = rows[i][0], cmax = cols[j][0];
            for (double v : rows[i]) if (v < rmin) rmin = v;
            for (double v : cols[j]) if (v > cmax) cmax = v;
            if (m[i][j] == rmin && m[i][j] == cmax)
                out << QString::asprintf("  (%d, %d) = %.3f\n", i, j, m[i][j]);
        }
    }
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QTextStream in(stdin);
    QTextStream out(stdout);
    QTextStream().setCodec("UTF-8");

    out << "Лабораторная работа 5. Вариант 6.\n";

    int n = 0;
    out << "Введите размер квадратной матрицы (NxN): ";
    out.flush();
    in >> n;
    Matrix mat(n, vector<double>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            in >> mat[i][j];

    out << "Исходная матрица:\n";
    PrintMatr(mat, out);

    double midl = 0.0, disp = 0.0;
    MidlDisp(mat, midl, disp);
    out << QString::asprintf("Midl = %.3f  Disp = %.3f\n", midl, disp);
    double sigma = std::sqrt(disp);
    out << QString::asprintf("Sigma = %.3f\n", sigma);

    CorrectMatr(mat, midl, sigma);
    out << "Откорректированная матрица:\n";
    PrintMatr(mat, out);

    int rows = 0, cols = 0;
    out << "\nЗАДАНИЕ 2. Вариант 6\n";
    out << "Введите размеры матрицы (строки столбцы): ";
    out.flush();
    in >> rows >> cols;
    Matrix v(rows, vector<double>(cols));
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            in >> v[i][j];

    out << "Исходная матрица:\n";
    PrintMatr(v, out);

    out << "Суммы элементов строк, содержащих отрицательный элемент:\n";
    for (double s : SumsOfRowsWithNegative(v))
        out << QString::asprintf("  %.3f\n", s);

    out << "Седловые точки (строка, столбец):\n";
    SaddlePoints(v, out);

    out.flush();
    return 0;
}