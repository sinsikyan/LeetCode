#include <cmath>

int mySqrt(int x, int low, int high) {
    if (low > high) return high; // base case

    int mid = low + (high - low) / 2;
    long long sq = 1LL * mid * mid;

    if (sq == x) return mid;
    if (sq > x) return mySqrt(x, low, mid - 1);
    return mySqrt(x, mid + 1, high);
}

int mySqrt(int x) {
    if (x < 2) return x;
    return mySqrt(x, 0, x / 2 + 1);
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(mySqrt(4), 2);
    ASSERT_EQ(mySqrt(8), 2);
    ASSERT_EQ(mySqrt(__INT_MAX__), 46340);
}