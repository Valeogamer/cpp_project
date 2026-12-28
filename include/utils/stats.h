#pragma once
#include <vector>
#include "sorting.h"
#include <stdexcept>

namespace my_stats{

/// @brief Вычесление среднего значения числового вектора
/// @tparam T тип элементов вектора
/// @param arr вектор чисел
/// @return среднее значение
template<typename T>
double mean(const std::vector<T>& arr){
    if (arr.empty()) return 0;
    if (arr.size() < 2) return arr[0];
    double summ{0};
    for (const auto& n : arr){ summ += n; }
    return static_cast<double>(summ / arr.size());
}

/// @brief Вычисление медианы числового вектора
/// @tparam T тип элементов вектора
/// @param arr копия вектора
/// @return значение медианы типа double
template<typename T>
double median(std::vector<T> arr){
    if(arr.empty()) return 0;
    if(arr.size() < 2) return arr[0];

    my_sort::bubbleSort(arr);
    size_t n = static_cast<size_t>(arr.size());
    if(n % 2 != 0){
        return static_cast<double>(arr[n / 2]);
    }
    else{
        size_t left_idx = static_cast<size_t>(n / 2 - 1);
        size_t right_idx = static_cast<size_t>(n / 2);
        return (static_cast<double>(arr[left_idx] + arr[right_idx])) / 2.0;
    }
}

struct Point {
    double x{};
    double y{};

    Point(double x = 0.0, double y = 0.0) : x(x), y(y) {}
};

struct CovMatrix2x2 {
    double varX{};
    double covXY{};
    double varY{};
};

CovMatrix2x2 computeCovariance(const std::vector<Point>& points) {
    if (points.size() < 2) {
        throw std::invalid_argument("Для выборочной ковариации нужно минимум 2 точки");
    }

    // 1. Вычисляем средние значения (центр масс)
    double meanX = 0.0;
    double meanY = 0.0;
    for (const auto& p : points) {
        meanX += p.x;
        meanY += p.y;
    }
    meanX /= points.size();
    meanY /= points.size();

    // 2. Считаем суммы квадратов и произведений отклонений
    double sumSqX = 0.0;
    double sumSqY = 0.0;
    double sumProdXY = 0.0;

    for (const auto& p : points) {
        double dx = p.x - meanX;
        double dy = p.y - meanY;

        sumSqX += dx * dx;
        sumSqY += dy * dy;
        sumProdXY += dx * dy;
    }

    // 3. Делим на (N - 1) для выборочной оценки
    double nMinus1 = static_cast<double>(points.size() - 1);

    return {
        sumSqX / nMinus1,
        sumProdXY / nMinus1,
        sumSqY / nMinus1
    };
}

} // namespace my_stats