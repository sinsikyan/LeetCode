#include "assert.hpp"
using namespace::std;

int main() {
    ASSERT_EQ(isPalindrome(121), true);
    ASSERT_EQ(isPalindrome(-121), false);
    ASSERT_EQ(isPalindrome(10), false);
}