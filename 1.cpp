#include <iostream>
#include <iomanip>
#include <cmath>

// Функция, заданная графически (Вариант 1)
double f(double x) {
    if (x < -3.0) {
        // Участок 1: Прямая, проходящая через (-6;-3) и (-3;0)
        // Уравнение: y = x + 3
        return x + 3.0;
    } 
    else if (x <= 1.0) {
        // Участок 2: Экспонента 3^x, проходит через (0;1) и (1;3)
        return pow(3.0, x);
    } 
    else if (x <= 5.0) {
        // Участок 3: Нижняя полуокружность, центр (3;3), радиус 2
        // Проходит через (1;3), (3;1), (5;3)
        double R = 2.0;
        double x0 = 3.0;
        double y0 = 3.0;
        return y0 - sqrt(R*R - (x - x0)*(x - x0));
    } 
    else {
        // Участок 4: Убывающая прямая, проходит через (5;3) и (7;0)
        // Уравнение: y = -1.5*x + 10.5
        return -1.5 * x + 10.5;
    }
}

int main() {
    double x_start, x_end, dx;
    std::cout << "Enter X_start, X_end, dx: ";
    std::cin >> x_start >> x_end >> dx;

    std::cout << std::setw(10) << "x" << " | " << std::setw(10) << "f(x)" << std::endl;
    std::cout << "---------------------" << std::endl;

    for (double x = x_start; x <= x_end; x += dx) {
        std::cout << std::setw(10) << x << " | " << std::setw(10) << f(x) << std::endl;
    }

    return 0;
}