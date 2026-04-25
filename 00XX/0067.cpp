#include <string>
#include <algorithm>
using namespace std;

string addBinary(string a, string b) {
    string result;
    int aIndex = a.size() - 1, bIndex = b.size() - 1, carry = 0;

    while (aIndex >= 0 || bIndex >= 0 || carry) {
        int sum = carry;
        if (aIndex >= 0) sum += a[aIndex--] - '0';
        if (bIndex >= 0) sum += b[bIndex--] - '0';
        result.push_back((sum % 2) + '0');
        carry = sum / 2;
    }

    reverse(result.begin(), result.end());
    return result;
}

#include "assert.hpp"

int main() {
    string a, b;

    a = "11";
    b = "1";
    ASSERT_EQ(addBinary(a,b), "100");

    a = "1010";
    b = "1011";
    ASSERT_EQ(addBinary(a,b), "10101");
}