int rangeBitwiseAnd(int left, int right) {
    while (left < right) {
        right = right & (right - 1); // clear lowest set bit
    }
    return right;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(rangeBitwiseAnd(5,7), 4);
    ASSERT_EQ(rangeBitwiseAnd(0,0), 0);
    ASSERT_EQ(rangeBitwiseAnd(1,2147483647), 0);
    ASSERT_EQ(rangeBitwiseAnd(2147483646,2147483647), 2147483646);
}