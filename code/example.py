import numpy as np

def runge_kutta_4(f, y0, x0, x_end, h):
    """
    Метод Рунге-Кутты 4-го порядка для решения ОДУ y' = f(x, y)
    
    Параметры:
    f - функция правой части
    y0 - начальное условие
    x0 - начальное значение x
    x_end - конечное значение x
    h - шаг интегрирования
    
    Возвращает:
    x_vals - массив значений x
    y_vals - массив значений y
    """
    n_steps = int((x_end - x0) / h) + 1
    x_vals = np.linspace(x0, x_end, n_steps)
    y_vals = np.zeros(n_steps)
    y_vals[0] = y0
    
    for i in range(n_steps - 1):
        x_n = x_vals[i]
        y_n = y_vals[i]
        
        k1 = f(x_n, y_n)
        k2 = f(x_n + h/2, y_n + h*k1/2)
        k3 = f(x_n + h/2, y_n + h*k2/2)
        k4 = f(x_n + h, y_n + h*k3)
        
        y_vals[i+1] = y_n + h*(k1 + 2*k2 + 2*k3 + k4)/6
    
    return x_vals, y_vals

def f_test(x, y):
    """Тестовая функция: dy/dx = y"""
    return y

def exact_solution(x):
    """Точное решение: y = e^x"""
    return np.exp(x)

# Пример использования
if __name__ == "__main__":
    x0, x_end = 0.0, 2.0
    y0 = 1.0
    h = 0.1
    
    x_vals, y_vals = runge_kutta_4(f_test, y0, x0, x_end, h)
    y_exact = exact_solution(x_vals)
    
    error = np.max(np.abs(y_vals - y_exact))
    print(f"Максимальная погрешность: {error:.2e}")