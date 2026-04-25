#include <string>
#include <algorithm>
#include "assert.hpp"
using namespace std;

int lengthOfLongestSubstringTwoDistinct(string s);

int main() {
    string s;
    
    s = "eceba";
    ASSERT_EQ(lengthOfLongestSubstringTwoDistinct(s), 3);

    s = "ccaabbb";
    ASSERT_EQ(lengthOfLongestSubstringTwoDistinct(s), 5);

    s = "kejfcoieurivcjnrijwcnirtbivrbntoijnir";
    ASSERT_EQ(lengthOfLongestSubstringTwoDistinct(s), 2);
}