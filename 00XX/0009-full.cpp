// make a complete reverse is faster than checking if it can be terminated
bool isPalindrome(int x) {
    if (x < 0) return false;

    long long rem = 0;
    int original = x;

    while (x != 0) {
        rem = rem * 10 + x % 10;
        x /= 10;
    }

    return rem == original;
}

#include "assert.hpp"
#include <iostream>

using namespace::std;

int main() {
    ASSERT_EQ(isPalindrome(121), true);
    ASSERT_EQ(isPalindrome(-121), false);
    ASSERT_EQ(isPalindrome(10), false);
}