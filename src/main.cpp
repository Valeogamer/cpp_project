#include "utils/mnk.h"
#include <iostream>
#include <vector>

int main() {
    try {
        // Тест 1: 2 точки -> идеальная прямая y = 1 + 2x
        std::vector<int> x1 = {1, 3};
        std::vector<int> y1 = {3, 7};

        auto c1 = mnk::fit(x1, y1);
        auto m1 = mnk::evaluate_metrics(x1, y1, c1);
        std::cout << "Тест 1 (прямая): y = " 
                  << c1[0] << " + " << c1[1] << "*x + " << c1[2] << "*x^2\n";
        std::cout << "Прогноз при x = 5: " << mnk::evaluate(c1, 5.0) 
                  << " | RMSE: " << m1.rmse << ", R2: " << m1.r2 << "\n\n";

        // Тест 2: 5 точек с небольшим шумом вокруг параболы y = 2 - 3x + x^2
        std::vector<int> x2 = {-1, 0, 1, 2, 3};
        std::vector<double> y2 = {6.1, 1.9, 0.2, -0.1, 2.1};

        auto c2 = mnk::fit(x2, y2);
        auto m2 = mnk::evaluate_metrics(x2, y2, c2);
        std::cout << "Тест 2 (парабола с шумом): y = " 
                  << c2[0] << " + " << c2[1] << "*x + " << c2[2] << "*x^2\n";
        std::cout << "Прогноз при x = 4: " << mnk::evaluate(c2, 4.0) 
                  << " | RMSE: " << m2.rmse << ", R2: " << m2.r2 << "\n";

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
    }

    return 0;
}
