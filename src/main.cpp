#include <iostream>
#include "utils/stats.h"

int main(){
    std::vector<int> data = {5, 2, 9, 1, 12};
    std::cout << my_stats::mean(data) <<std::endl;
    return 0;
}