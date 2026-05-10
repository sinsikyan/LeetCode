#include <vector>
using namespace std;

vector<int> getRow(int rowIndex) {
    vector<int> output = {1};
    for (int i=1; i<=rowIndex; i++) {
        int value = (long) output.back() * (rowIndex-i+1) / i;
        output.push_back(value);
    }
    return output;
}

#include "assert.hpp"

int main() {
    vector<int> output;

    output = {1,3,3,1};
    ASSERT_EQ(getRow(3), output);

    output = {1};
    ASSERT_EQ(getRow(0), output);

    output = {1,1};
    ASSERT_EQ(getRow(1), output);
}