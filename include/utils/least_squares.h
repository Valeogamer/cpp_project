#pragma once
#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace mnk{

inline int get_degree(std::size_t data_size) {
    int degree {0};
    if (data_size > 2) { degree = 2; }
    else if (data_size > 0) { degree = 1; }
    return degree;
}

} // namespace mnk