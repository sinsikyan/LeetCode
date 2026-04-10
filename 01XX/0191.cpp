int hammingWeight(int n) {
    int cnt = 0;
    while (n) {
        n &= (n - 1); // clears lowest set bit
        cnt++;
    }
    return cnt;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(hammingWeight(11), 3);
    ASSERT_EQ(hammingWeight(128), 1);
}