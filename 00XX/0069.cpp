#include <cmath>

int mySqrt(int x) {
    int low = 0, high = x;
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        long long sq = mid * mid;
        if (sq == x) return mid;
        if (sq < x) low = mid + 1;
        else high = mid - 1;
    }
    return high;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(mySqrt(4), 2);
    ASSERT_EQ(mySqrt(8), 2);
    ASSERT_EQ(mySqrt(__INT_MAX__), 46340);
}