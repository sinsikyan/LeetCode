int rangeBitwiseAnd(int left, int right) {
    while (left < right) {
        right = right & (right - 1); // clear lowest set bit
    }
    return right;
}

#include "0201.hpp"