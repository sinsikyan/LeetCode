#include <array>
#include <vector>
using namespace std;

vector<vector<int>> generate(int numRows) {
    vector<vector<int>> output = {{1}};
    for (int i=1; i<numRows; i++) {
        vector<int> level;
        for (int j=0; j<=output[i-1].size(); j++) {
            if (j==0 or j==output[i-1].size()) level.push_back(1);
            else level.push_back(output[i-1][j-1] + output[i-1][j]);
        }
        output.push_back(level);
    }
    return output;
}

#include "assert.hpp"

int main() {
    vector<vector<int>> output;

    output = {{1}, {1,1}, {1,2,1}, {1,3,3,1}, {1,4,6,4,1}};
    ASSERT_EQ(generate(5), output);

    output = {{1}};
    ASSERT_EQ(generate(1), output);
}