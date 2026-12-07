#include <iostream>
#include "utils/sorting.h"

int main(){
    std::vector<int> data = {5, 2, 9, 1};
    my_sort::bubbleSort(data, std::greater<>{});
    for(const auto& n : data){
        std::cout << n << " ";
    }
    std::cout << std::endl;
    return 0;
}