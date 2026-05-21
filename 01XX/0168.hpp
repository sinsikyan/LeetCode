#include "assert.hpp"

string convertToTitle(int columnNumber);

int main() {
    string output;

    ASSERT_EQ(convertToTitle(1), "A");
    ASSERT_EQ(convertToTitle(27), "AA");
    ASSERT_EQ(convertToTitle(28), "AB");
    ASSERT_EQ(convertToTitle(701), "ZY");  
}