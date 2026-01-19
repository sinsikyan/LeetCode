#include <vector>
using namespace std;

vector<int> plusOne(vector<int>& digits) {
    int n = digits.size();
    for (int i = n - 1; i >= 0; --i) {
        if (digits[i] < 9) {
            digits[i]++; 
            return digits; // no carry, done
        }
        digits[i] = 0; // set to 0, carry continues
    }
    // if all digits were 9
    digits.insert(digits.begin(), 1);
    return digits;
}

#include "assert.hpp"

int main() {
    vector<int> digits, answer;

    digits = {1,2,3};
    answer = {1,2,4};
    ASSERT_EQ(plusOne(digits), answer);

    digits = {4,3,2,1};
    answer = {4,3,2,2};
    ASSERT_EQ(plusOne(digits), answer);

    digits = {9};
    answer = {1,0};
    ASSERT_EQ(plusOne(digits), answer);
}