bool isPowerOfTwo(int n) {
    return (n>0) and (n & (n-1)) == 0;
}

#include "assert.hpp"

int main() {
    ASSERT_TRUE(isPowerOfTwo(1));
    ASSERT_TRUE(isPowerOfTwo(16));
    ASSERT_FALSE(isPowerOfTwo(3));
    ASSERT_FALSE(isPowerOfTwo(0));
}