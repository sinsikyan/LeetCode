bool isPalindrome(int x) {
    // Negative numbers and numbers ending with 0 (except 0 itself) are not palindromes
    if (x < 0 || (x % 10 == 0 && x != 0)) {
        return false;
    } 
    
    int reversedHalf = 0; 
    while (x > reversedHalf) { 
        reversedHalf = reversedHalf * 10 + x % 10;
        x /= 10;
    } 
    
    // For even length numbers: x == reversedHalf 
    // For odd length numbers: x == reversedHalf / 10 
    return (x == reversedHalf || x == reversedHalf / 10); 
}

#include "assert.hpp"
#include <iostream>

using namespace::std;

int main() {
    ASSERT_EQ(isPalindrome(121), true);
    ASSERT_EQ(isPalindrome(-121), false);
    ASSERT_EQ(isPalindrome(10), false);
}