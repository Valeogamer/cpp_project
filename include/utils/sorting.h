#pragma once
#include <vector>
#include <utility>    // для std::swap
#include <functional> // для std::less

namespace my_sort{

/// @brief Пузырьковая сортировка с поддержкой компаратора
/// @tparam T тип элементов вектора
/// @tparam Compare тип компаратора (по умолчанию сортировка по возрастанию) чтобы было по убыванию нужно передать std::greater<>{}
/// @param arr вектор для сортировки
/// @param comp функция или функтор сравнения двух элементов
template<typename T, typename Compare = std::less<T>>
void bubbleSort(std::vector<T>& arr, Compare comp = Compare{}) {
    if (arr.size() < 2) return;

    for (size_t i = 0; i < arr.size(); i++) {
        bool swapped = false;
        for (size_t j = 0; j < arr.size() - 1 - i; j++) {
            if (comp(arr[j + 1], arr[j])) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

}