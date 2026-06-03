#include <bits/stdc++.h>
using namespace std;

// Плотность распределения f(x) = 4/π * 1/(1+x^2) на (0,1)
double f(double x) {
    if (x <= 0.0 || x >= 1.0) return 0.0;
    return (4.0 / M_PI) * (1.0 / (1.0 + x * x));
}

// Функция распределения F(x) = ∫[0,x] f(t) dt = (4/π) * arctg(x) на (0,1)
double F(double x) {
    if (x <= 0.0) return 0.0;
    if (x >= 1.0) return 1.0;
    return (4.0 / M_PI) * atan(x);
}

int main() {
    ifstream fin("input.txt");
    if (!fin) {
        cout << "Ошибка: не найден файл input.txt" << endl;
        return 1;
    }
    vector<double> data;
    double x;
    while (fin >> x) data.push_back(x);
    fin.close();

    int n = data.size();

    // Сортируем выборку
    sort(data.begin(), data.end());

    // Эмпирическая функция распределения F_n(x)
    // Статистика Колмогорова: D_n = max|F_n(x) - F(x)|
    double Dn = 0.0;
    for (int i = 0; i < n; i++) {
        double Fn_left = (double)i / n;          // F_n(x_i - 0)
        double Fn_right = (double)(i + 1) / n;   // F_n(x_i + 0)
        double Fx = F(data[i]);                  // Теоретическая F(x_i)

        double diff1 = fabs(Fx - Fn_left);
        double diff2 = fabs(Fn_right - Fx);

        if (diff1 > Dn) Dn = diff1;
        if (diff2 > Dn) Dn = diff2;
    }

    // Статистика Колмогорова с поправкой: λ = D_n * √n
    double lambda = Dn * sqrt(n);

    // Критические значения λα для критерия Колмогорова (α = 0.05)
    // λ_0.05 = 1.36
    double lambda_crit = 1.36;

    // Запись результата
    ofstream fout("kolmogorov_result.txt");
    fout << "КРИТЕРИЙ СОГЛАСИЯ КОЛМОГОРОВА" << endl;
    fout << "=======================================" << endl;
    fout << "Проверка соответствия закону с плотностью:" << endl;
    fout << "f(x) = 4/π * 1/(1+x^2),  x ∈ (0,1)" << endl;
    fout << "f(x) = 0,                x ∉ (0,1)" << endl << endl;

    fout << "Объём выборки n = " << n << endl;
    fout << "Уровень значимости α = 0.05" << endl;
    fout << "Критическое значение λ_крит = " << lambda_crit << endl;
    fout << endl;

    fout << "Статистика Колмогорова:" << endl;
    fout << "D_n = max|F_n(x) - F(x)| = " << fixed << setprecision(6) << Dn << endl;
    fout << "λ = D_n · √n = " << Dn << " · √" << n 
         << " = " << fixed << setprecision(4) << lambda << endl << endl;

    fout << "Сравнение: λ = " << lambda << ", λ_крит = " << lambda_crit << endl;

    if (lambda < lambda_crit) {
        fout << "ВЫВОД: λ = " << lambda << " < λ_крит = " << lambda_crit << endl;
        fout << "Гипотеза о соответствии выборки заданному закону" << endl;
        fout << "распределения НЕ ОТВЕРГАЕТСЯ на уровне значимости 0.05" << endl;
    } else {
        fout << "ВЫВОД: λ = " << lambda << " ≥ λ_крит = " << lambda_crit << endl;
        fout << "Гипотеза о соответствии выборки заданному закону" << endl;
        fout << "распределения ОТВЕРГАЕТСЯ на уровне значимости 0.05" << endl;
    }

    fout.close();
    cout << "Готово! Результат сохранён в kolmogorov_result.txt" << endl;

    return 0;
}
