#include <bits/stdc++.h>
using namespace std;

// Функция нормального распределения
double normal_cdf(double x, double mean, double stddev) {
    return 0.5 * (1.0 + erf((x - mean) / (stddev * sqrt(2.0))));
}

int main() {
    ifstream fin("input.txt");
    vector<double> data;
    double x;
    while (fin >> x) data.push_back(x);
    fin.close();
    
    int n = data.size();
    
    // Параметры нормального распределения (из задания 5)
    double mean = -5.104;
    double stddev = 3.181;
    
    // Минимум и максимум
    double min_val = *min_element(data.begin(), data.end());
    double max_val = *max_element(data.begin(), data.end());
    
    // 10 интервалов
    int k = 10;
    double width = (max_val - min_val) / k;
    
    // Эмпирические частоты
    vector<int> n_emp(k, 0);
    for (double val : data) {
        int idx = (int)((val - min_val) / width);
        if (idx >= k) idx = k - 1;
        n_emp[idx]++;
    }
    
    // Теоретические частоты
    vector<double> n_theor(k, 0);
    for (int i = 0; i < k; i++) {
        double left = min_val + i * width;
        double right = left + width;
        double p = normal_cdf(right, mean, stddev) - normal_cdf(left, mean, stddev);
        n_theor[i] = n * p;
    }
    
    // Объединяем интервалы, где n_theor < 5
    vector<double> emp_merged, theor_merged;
    double emp_sum = 0, theor_sum = 0;
    
    for (int i = 0; i < k; i++) {
        emp_sum += n_emp[i];
        theor_sum += n_theor[i];
        if (theor_sum >= 5 || i == k - 1) {
            emp_merged.push_back(emp_sum);
            theor_merged.push_back(theor_sum);
            emp_sum = 0;
            theor_sum = 0;
        }
    }
    
    // Если последний интервал < 5, объединяем с предыдущим
    if (theor_merged.size() >= 2 && theor_merged.back() < 5) {
        emp_merged[emp_merged.size()-2] += emp_merged.back();
        theor_merged[theor_merged.size()-2] += theor_merged.back();
        emp_merged.pop_back();
        theor_merged.pop_back();
    }
    
    int m = emp_merged.size(); // число интервалов после объединения
    
    // Статистика хи-квадрат
    double chi2 = 0;
    for (int i = 0; i < m; i++) {
        chi2 += (emp_merged[i] - theor_merged[i]) * (emp_merged[i] - theor_merged[i]) / theor_merged[i];
    }
    
    // Степени свободы: m - 1 - 2 = m - 3 (оценили 2 параметра)
    int df = m - 3;
    
    // Критическое значение для α = 0.05
    // Табличные значения χ²:
    double chi2_crit_table[] = {0, 3.841, 5.991, 7.815, 9.488, 11.070, 12.592, 14.067, 15.507, 16.919, 18.307};
    double chi2_crit = (df >= 1 && df <= 10) ? chi2_crit_table[df] : 0;
    
    ofstream fout("chi2_result.txt");
    fout << "КРИТЕРИЙ ПИРСОНА χ² ДЛЯ НОРМАЛЬНОГО РАСПРЕДЕЛЕНИЯ" << endl;
    fout << "=================================================" << endl;
    fout << "Параметры: μ = " << mean << ", σ = " << stddev << endl;
    fout << "Уровень значимости α = 0.05" << endl << endl;
    
    fout << "Интервалы после объединения (теор. частота ≥ 5):" << endl;
    for (int i = 0; i < m; i++) {
        fout << "Интервал " << i+1 << ": эмп. = " << emp_merged[i] 
             << ", теор. = " << fixed << setprecision(2) << theor_merged[i] << endl;
    }
    
    fout << endl;
    fout << "Число интервалов m = " << m << endl;
    fout << "Число степеней свободы df = " << m << " - 3 = " << df << endl;
    fout << "Статистика χ² = " << fixed << setprecision(4) << chi2 << endl;
    fout << "Критическое значение χ²_крит = " << chi2_crit << endl << endl;
    
    if (chi2 < chi2_crit) {
        fout << "ВЫВОД: χ² = " << chi2 << " < χ²_крит = " << chi2_crit << endl;
        fout << "Гипотеза о нормальном распределении НЕ ОТВЕРГАЕТСЯ на уровне значимости 0.05" << endl;
    } else {
        fout << "ВЫВОД: χ² = " << chi2 << " ≥ χ²_крит = " << chi2_crit << endl;
        fout << "Гипотеза о нормальном распределении ОТВЕРГАЕТСЯ на уровне значимости 0.05" << endl;
    }
    
    fout.close();
    cout << "Результат сохранён в chi2_result.txt" << endl;
    
    return 0;
}
