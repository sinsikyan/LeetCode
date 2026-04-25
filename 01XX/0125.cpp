#include <cctype>
#include <string>
using namespace std;

bool isPalindrome(const string& s) {
    int left = 0;
    int right = s.size() - 1;

    while (left < right) {
        if (!isalnum(s[left])) {
            left++;
        } else if (!isalnum(s[right])) {
            right--;
        } else {
            if (tolower(s[left]) != tolower(s[right])) {
                return false;
            }
            left++;
            right--;
        }
    }
    return true;
}

#include "assert.hpp"

int main() {
    ASSERT_TRUE(isPalindrome("A man, a plan, a canal: Panama"));
    ASSERT_FALSE(isPalindrome("race a car"));
    ASSERT_TRUE(isPalindrome(" "));
    return 0;
}