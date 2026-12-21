#pragma once
#include <array>
#include <cstddef>
#include <cmath>
#include <stdexcept>
#include <type_traits>
#include <vector>
#include <utility>

namespace mnk{

inline int get_degree(std::size_t data_size) {
    int degree {0};
    if (data_size > 2) { degree = 2; }
    else if (data_size > 1) { degree = 1; }
    return degree;
}

// Храним расширенную матрицу 3x4 на стеке (без выделения динамической памяти)
struct AugmentedMatrix{
    std::array<std::array<double, 4>, 3> data{}; // Все ячейки заполнены нулями
    int size = 0; // Рабочий размер для прямой = 2, для параболы 3.
};

template <typename Tx, typename Ty>
inline AugmentedMatrix build_matrix(const std::vector<Tx>& x,
                                    const std::vector<Ty>& y,
                                    int degree) {
    static_assert(std::is_arithmetic_v<Tx> && std::is_arithmetic_v<Ty>, "Типы элементов x и y должны быть числовыми");
    if (x.size() != y.size() || x.empty()) {
        throw std::invalid_argument("Массивы x и y должны быть непустыми и равными по длине");
    }
    
    double s0 = static_cast<double>(x.size());
    double s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    double t0 = 0.0, t1 = 0.0, t2 = 0.0;

    for (std::size_t i = 0; i < x.size(); ++i) {
        // Сразу приводим текущие элементы к double перед умножением
        double xi = static_cast<double>(x[i]);
        double yi = static_cast<double>(y[i]);
        double x2 = xi * xi;

        s1 += xi;
        s2 += x2;
        t0 += yi;
        t1 += xi * yi;

        if (degree == 2) {
            s3 += x2 * xi;
            s4 += x2 * x2;
            t2 += x2 * yi;
        }
    }

    // 2. Сборка матрицы
    AugmentedMatrix mat;
    mat.size = degree + 1;

    mat.data[0] = {s0, s1, s2, 0.0};
    mat.data[1] = {s1, s2, s3, 0.0};
    mat.data[2] = {s2, s3, s4, 0.0};

    mat.data[0][mat.size] = t0;
    mat.data[1][mat.size] = t1;
    mat.data[2][mat.size] = t2;

    return mat;
}

// Возвращает массив {a0, a1, a2} (для прямой a2 будет равен 0.0)
inline std::array<double, 3> solve_gauss(AugmentedMatrix mat) {
    int n = mat.size;
    if (n <= 0 || n > 3) {
        throw std::invalid_argument("Некорректный размер матрицы");
    }

    // 1. Прямой ход (приведение к верхнетреугольному виду)
    for (int i = 0; i < n; ++i) {
        // Ищем строку с максимальным по модулю элементом в текущем столбце
        int max_row = i;
        for (int k = i + 1; k < n; ++k) {
            if (std::abs(mat.data[k][i]) > std::abs(mat.data[max_row][i])) {
                max_row = k;
            }
        }

        // Меняем текущую строку с найденной
        std::swap(mat.data[i], mat.data[max_row]);

        // Проверка на вырожденность (например, если все x одинаковые)
        if (std::abs(mat.data[i][i]) < 1e-12) {
            throw std::runtime_error("Система вырождена: невозможно найти коэффициенты");
        }

        // Обнуляем элементы под диагональю
        for (int k = i + 1; k < n; ++k) {
            double factor = mat.data[k][i] / mat.data[i][i];
            for (int j = i; j <= n; ++j) {
                mat.data[k][j] -= factor * mat.data[i][j];
            }
        }
    }

    // 2. Обратный ход (нахождение неизвестных a0, a1, a2)
    std::array<double, 3> coeffs{0.0, 0.0, 0.0};
    for (int i = n - 1; i >= 0; --i) {
        double sum = mat.data[i][n]; // Правая часть уравнения
        for (int j = i + 1; j < n; ++j) {
            sum -= mat.data[i][j] * coeffs[j];
        }
        coeffs[i] = sum / mat.data[i][i];
    }

    return coeffs;
}

template <typename Tx, typename Ty>
inline std::array<double, 3> fit(const std::vector<Tx>& x, const std::vector<Ty>& y) {
    int degree = get_degree(x.size());
    AugmentedMatrix mat = build_matrix(x, y, degree);
    return solve_gauss(mat);
}

// Вспомогательная функция для вычисления y(x) по найденным коэффициентам
inline double evaluate(const std::array<double, 3>& coeffs, double x) {
    // Схема Горнера: a0 + x * (a1 + x * a2)
    return coeffs[0] + x * (coeffs[1] + x * coeffs[2]);
}

struct Metrics {
    double rmse = 0.0; // Среднеквадратичная ошибка - сумма всех отклонений
    double r2 = 0.0;   // Коэффициент детерминации (от 0 до 1), где модель подобрана:  1-идеально, 0.85-хорошо, <= 0 - плохо
};

template <typename Tx, typename Ty>
inline Metrics evaluate_metrics(const std::vector<Tx>& x,
                                const std::vector<Ty>& y,
                                const std::array<double, 3>& coeffs) {
    if (x.size() != y.size() || x.empty()) {
        throw std::invalid_argument("Массивы x и y должны быть непустыми и равными по длине");
    }

    double sum_y = 0.0;
    for (const auto& yi : y) {
        sum_y += static_cast<double>(yi);
    }
    double mean_y = sum_y / static_cast<double>(y.size());

    double ss_res = 0.0; // Сумма квадратов остатков (ошибок)
    double ss_tot = 0.0; // Общая сумма квадратов

    for (std::size_t i = 0; i < x.size(); ++i) {
        double xi = static_cast<double>(x[i]);
        double yi = static_cast<double>(y[i]);
        double y_pred = evaluate(coeffs, xi);

        double diff_res = yi - y_pred;
        double diff_tot = yi - mean_y;

        ss_res += diff_res * diff_res;
        ss_tot += diff_tot * diff_tot;
    }

    Metrics m;
    m.rmse = std::sqrt(ss_res / static_cast<double>(x.size()));
    m.r2 = (ss_tot > 1e-12) ? (1.0 - ss_res / ss_tot) : 1.0;
    return m;
}


} // namespace mnk