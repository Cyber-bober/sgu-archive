#include <bits/stdc++.h>
using namespace std;

int main() {
    ifstream fin("input.txt");
    if (!fin) {
        cout << "Ошибка: не найден файл input.txt" << endl;
        return 1;
    }

    vector<double> data;
    double x;
    while (fin >> x) {
        data.push_back(x);
    }
    fin.close();

    int n = data.size();
    if (n == 0) {
        cout << "Ошибка: файл пуст" << endl;
        return 1;
    }

    //Выборочное среднее
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += data[i];
    }
    double mean = sum / n;

    //Выборочная дисперсия
    double var = 0;
    for (int i = 0; i < n; i++) {
        var += (data[i] - mean) * (data[i] - mean);
    }
    var /= n;

    //Среднее квадратическое отклонение
    double stddev = sqrt(var);

    //Центральные моменты m3 и m4
    double m3 = 0, m4 = 0;
    for (int i = 0; i < n; i++) {
        double diff = data[i] - mean;
        m3 += diff * diff * diff;
        m4 += diff * diff * diff * diff;
    }
    m3 /= n;
    m4 /= n;

    //Коэффициент асимметрии
    double skew = m3 / (stddev * stddev * stddev);

    //Коэффициент эксцесса
    double kurt = m4 / (stddev * stddev * stddev * stddev) - 3;

    //Гистограмма (10 интервалов)
    double min_val = *min_element(data.begin(), data.end());
    double max_val = *max_element(data.begin(), data.end());
    int intervals = 10;
    double width = (max_val - min_val) / intervals;
    vector<int> hist(intervals, 0);

    for (int i = 0; i < n; i++) {
        int idx = (int)((data[i] - min_val) / width);
        if (idx >= intervals) idx = intervals - 1;
        hist[idx]++;
    }

    //Эмпирическая функция распределения (в серединах интервалов)
    sort(data.begin(), data.end());
    vector<pair<double, double>> emp_fn; // (x, F_n(x))

    for (int i = 0; i < intervals; i++) {
        double mid = min_val + (i + 0.5) * width;
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (data[j] <= mid) count++;
            else break;
        }
        emp_fn.push_back({mid, (double)count / n});
    }

    //Запись результата
    ofstream fout("output.txt");
    if (!fout) {
        cout << "Ошибка: не удалось создать output.txt" << endl;
        return 1;
    }

    fout << "СТАТИСТИКА ВЫБОРКИ" << endl;
    fout << "n = " << n << endl;
    fout << setprecision(4);
    fout << "Среднее: " << mean << endl;
    fout << "Дисперсия: " << var << endl;
    fout << "СКО: " << stddev << endl;
    fout << "Асимметрия: " << skew << endl;
    fout << "Эксцесс: " << kurt << endl;
    fout << "---------------" << endl;

    fout << "ГИСТОГРАММА (10 интервалов)" << endl;
    for (int i = 0; i < intervals; i++) {
        double left = min_val + i * width;
        double right = left + width;
        fout << "[" << left << "; " << right << ") : " << hist[i] << endl;
    }
    fout << endl;

    fout << "ЭМПИРИЧЕСКАЯ ФУНКЦИЯ РАСПРЕДЕЛЕНИЯ" << endl;
    for (auto p : emp_fn) {
        fout << "F(" << p.first << ") = " << p.second << endl;
    }

    fout.close();

    cout << "Готово! Результат записан в output.txt\n";
    return 0;
}
