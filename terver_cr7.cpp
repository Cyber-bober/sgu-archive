#include <bits/stdc++.h>
using namespace std;

int main() {
    // Чтение выборки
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
    double min_val = *min_element(data.begin(), data.end());
    double max_val = *max_element(data.begin(), data.end());

    // Число интервалов (по формуле Стерджеса: k ≈ 1 + 3.322*lg(n))
    int k = 1 + 3.322 * log10(n);
    if (k < 5) k = 5;

    double width = (max_val - min_val) / k;

    // Эмпирические частоты
    vector<int> n_emp(k, 0);
    for (double val : data) {
        int idx = (int)((val - min_val) / width);
        if (idx >= k) idx = k - 1;
        n_emp[idx]++;
    }

    // Теоретические частоты для равномерного распределения
    // Теоретическая вероятность попадания в любой интервал = 1/k
    double n_theor_uniform = (double)n / k;

    // Объединяем интервалы, где теоретическая частота < 5
    vector<double> emp_merged, theor_merged;
    double emp_sum = 0, theor_sum = 0;

    for (int i = 0; i < k; i++) {
        emp_sum += n_emp[i];
        theor_sum += n_theor_uniform;
        if (theor_sum >= 5 || i == k - 1) {
            emp_merged.push_back(emp_sum);
            theor_merged.push_back(theor_sum);
            emp_sum = 0;
            theor_sum = 0;
        }
    }

    // Если последний интервал < 5, объединяем с предыдущим
    if (theor_merged.size() >= 2 && theor_merged.back() < 5) {
        emp_merged[emp_merged.size() - 2] += emp_merged.back();
        theor_merged[theor_merged.size() - 2] += theor_merged.back();
        emp_merged.pop_back();
        theor_merged.pop_back();
    }

    int m = emp_merged.size();

    // Статистика хи-квадрат
    double chi2 = 0;
    for (int i = 0; i < m; i++) {
        chi2 += (emp_merged[i] - theor_merged[i]) * 
                (emp_merged[i] - theor_merged[i]) / theor_merged[i];
    }

    // Степени свободы: df = m - 1 (нет оценённых параметров —
    // границы равномерного распределения известны из выборки как min и max,
    // но если считаем, что параметры НЕ оценивались: df = m - 1.
    // Если границы a и b считаем оценёнными по выборке: df = m - 3.
    // Обычно для равномерного с известными границами: df = m - 1.
    int df = m - 1;

    // Критические значения χ² для α = 0.05
    double chi2_crit_table[] = {0, 3.841, 5.991, 7.815, 9.488, 11.070,
                                12.592, 14.067, 15.507, 16.919, 18.307,
                                19.675, 21.026, 22.362, 23.685};
    double chi2_crit = (df >= 1 && df <= 14) ? chi2_crit_table[df] : 0;

    // Запись результата
    ofstream fout("chi2_uniform_result.txt");
    fout << "КРИТЕРИЙ ПИРСОНA χ² ДЛЯ РАВНОМЕРНОГО РАСПРЕДЕЛЕНИЯ" << endl;
    fout << "====================================================" << endl;
    fout << "Объём выборки n = " << n << endl;
    fout << "Диапазон: [" << min_val << "; " << max_val << "]" << endl;
    fout << "Число интервалов (Стерджес) k = " << k << endl;
    fout << "Уровень значимости α = 0.05" << endl << endl;

    fout << "Теоретическая частота на интервал = " << n << " / " << k 
         << " = " << fixed << setprecision(2) << n_theor_uniform << endl;
    fout << "После объединения (теор. частота ≥ 5):" << endl;
    fout << "Число интервалов m = " << m << endl << endl;

    fout << "Интервалы:" << endl;
    double cur_left = min_val;
    int global_idx = 0;
    for (int i = 0; i < m; i++) {
        fout << "Интервал " << i + 1 << ": эмп. = " << emp_merged[i]
             << ", теор. = " << theor_merged[i] << endl;
    }

    fout << endl;
    fout << "Число степеней свободы df = " << m << " - 1 = " << df << endl;
    fout << "Статистика χ² = " << fixed << setprecision(4) << chi2 << endl;
    fout << "Критическое значение χ²_крит = " << chi2_crit << endl << endl;

    if (chi2 < chi2_crit) {
        fout << "ВЫВОД: χ² = " << chi2 << " < χ²_крит = " << chi2_crit << endl;
        fout << "Гипотеза о равномерном распределении НЕ ОТВЕРГАЕТСЯ" << endl;
    } else {
        fout << "ВЫВОД: χ² = " << chi2 << " ≥ χ²_крит = " << chi2_crit << endl;
        fout << "Гипотеза о равномерном распределении ОТВЕРГАЕТСЯ" << endl;
    }

    fout.close();
    cout << "Готово! Результат сохранён в chi2_uniform_result.txt" << endl;

    return 0;
}
