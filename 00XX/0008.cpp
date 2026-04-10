#include <string>
#include <climits>
using namespace std;

int myAtoi(string s) {
    int i = 0, sign = 1;
    long num = 0;

    // 1. Whitespace: Ignore any leading whitespace (" ").
    while(s[i]==' ') i++;

    // 2. Signedness: Determine the sign by checking if the next character is '-' or '+', assuming positivity if neither present.
    if (s[i]=='-') {
        sign = -1;
        i++;
    } else if (s[i]=='+') i++;

    // 3. Conversion:
    for(;i<s.length(); i++) {
        if (s[i]<'0' or '9'<s[i]) break;
        num *=10;
        num += s[i]-'0';
        // 4.Rounding
        if (num * sign<INT_MIN) return INT_MIN;
        if (num * sign>INT_MAX) return INT_MAX;

    }
    return num * sign;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(myAtoi("  +  413"), 0);
    ASSERT_EQ(myAtoi("21474836460"), INT_MAX);
    ASSERT_EQ(myAtoi("-+12"), 0);
    ASSERT_EQ(myAtoi("+1"), 1);
    ASSERT_EQ(myAtoi("42"), 42);
    ASSERT_EQ(myAtoi("-042"), -42);
    ASSERT_EQ(myAtoi("1337c0d3"), 1337);
    ASSERT_EQ(myAtoi("0-1"), 0);
    ASSERT_EQ(myAtoi("words and 987"), 0);
    ASSERT_EQ(myAtoi("-91283472332"), -2147483648);
}