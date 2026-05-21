int addDigits(int num) {
    if (num == 0) return 0;
    int rem = num % 9;
    return rem == 0 ? 9 : rem;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(addDigits(38), 2);
    ASSERT_EQ(addDigits(0), 0);
    ASSERT_EQ(addDigits(9), 9);
    ASSERT_EQ(addDigits(18), 9);
}