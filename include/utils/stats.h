#pragma once
#include <vector>
#include "sorting.h"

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

} // namespace my_stats