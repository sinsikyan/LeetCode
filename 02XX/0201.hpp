#include "assert.hpp"

int rangeBitwiseAnd(int left, int right);

int main() {
    ASSERT_EQ(rangeBitwiseAnd(5,7), 4);
    ASSERT_EQ(rangeBitwiseAnd(0,0), 0);
    ASSERT_EQ(rangeBitwiseAnd(1,2147483647), 0);
    ASSERT_EQ(rangeBitwiseAnd(2147483646,2147483647), 2147483646);
}