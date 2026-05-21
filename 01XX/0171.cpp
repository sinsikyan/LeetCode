#include <string>
using namespace std;

int titleToNumber(string columnTitle) {
    int result = 0;
    for (char c : columnTitle) {
        result = result * 26 + (c - 'A' + 1);
    }
    return result;
}


#include "assert.hpp"

int main() {
    ASSERT_EQ(titleToNumber("A"), 1);
    ASSERT_EQ(titleToNumber("AB"), 28);
    ASSERT_EQ(titleToNumber("ZY"), 701);
}