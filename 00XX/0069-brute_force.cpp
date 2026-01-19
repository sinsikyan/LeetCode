#include <cmath>

int mySqrt(int x) {
    for (int i=0; i<__INT_MAX__; i++) {
        if (x<pow(i+1,2)) return i;
    }
    return 0;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(mySqrt(4), 2);
    ASSERT_EQ(mySqrt(8), 2);
    ASSERT_EQ(mySqrt(__INT_MAX__), 46340);
}