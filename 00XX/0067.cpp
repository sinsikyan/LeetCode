#include <string>
#include <algorithm>
using namespace std;

string addBinary(string a, string b) {
    string result;
    int i = a.size() - 1, j = b.size() - 1, carry = 0;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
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