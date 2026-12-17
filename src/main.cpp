#include "utils/mnk.h"
#include <iostream>
#include <vector>


int main() {
    try {
        // Тест 1: 2 точки -> должна построиться прямая y = 1 + 2x
        std::vector<int> x1 = {1, 3};
        std::vector<int> y1 = {3, 7};

        auto c1 = mnk::fit(x1, y1);
        std::cout << "Тест 1 (прямая): y = " 
                  << c1[0] << " + " << c1[1] << "*x + " << c1[2] << "*x^2\n";
        std::cout << "Прогноз при x = 5: " << mnk::evaluate(c1, 5.0) << "\n\n";

        // Тест 2: 5 точек -> должна построиться парабола y = 2 - 3x + 1*x^2
        std::vector<int> x2 = {-1, 0, 1, 2, 3};
        std::vector<double> y2 = {6.0, 2.0, 0.0, 0.0, 2.0};

        auto c2 = mnk::fit(x2, y2);
        std::cout << "Тест 2 (парабола): y = " 
                  << c2[0] << " + " << c2[1] << "*x + " << c2[2] << "*x^2\n";
        std::cout << "Прогноз при x = 4: " << mnk::evaluate(c2, 4.0) << "\n";

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
    }

    return 0;
}
