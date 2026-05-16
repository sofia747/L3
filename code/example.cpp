#include <iostream>
#include <vector>
#include <cmath>
#include <functional>

/**
 * Метод Рунге-Кутты 4-го порядка
 * @param f функция правой части dy/dx = f(x, y)
 * @param y0 начальное условие
 * @param x0 начальное значение x
 * @param x_end конечное значение x
 * @param h шаг интегрирования
 * @return пара векторов (x_vals, y_vals)
 */
std::pair<std::vector<double>, std::vector<double>> 
rungeKutta4(std::function<double(double, double)> f,
            double y0, double x0, double x_end, double h) {
    
    int n_steps = static_cast<int>((x_end - x0) / h) + 1;
    std::vector<double> x_vals(n_steps);
    std::vector<double> y_vals(n_steps);
    
    x_vals[0] = x0;
    y_vals[0] = y0;
    
    for (int i = 0; i < n_steps - 1; ++i) {
        double x_n = x_vals[i];
        double y_n = y_vals[i];
        
        double k1 = f(x_n, y_n);
        double k2 = f(x_n + h/2.0, y_n + h * k1 / 2.0);
        double k3 = f(x_n + h/2.0, y_n + h * k2 / 2.0);
        double k4 = f(x_n + h, y_n + h * k3);
        
        y_vals[i+1] = y_n + h * (k1 + 2.0*k2 + 2.0*k3 + k4) / 6.0;
        x_vals[i+1] = x_n + h;
    }
    
    return {x_vals, y_vals};
}

// Тестовая функция
double f_test(double x, double y) {
    return y;  // dy/dx = y
}

double exact_solution(double x) {
    return std::exp(x);
}

int main() {
    double x0 = 0.0, x_end = 2.0, y0 = 1.0, h = 0.1;
    
    auto [x_vals, y_vals] = rungeKutta4(f_test, y0, x0, x_end, h);
    
    std::cout << "x\ty\n";
    for (size_t i = 0; i < x_vals.size(); ++i) {
        std::cout << x_vals[i] << "\t" << y_vals[i] << "\n";
    }
    
    return 0;
}