#include <vector>
using namespace std;

int minimumTotal(vector<vector<int>>& triangle) {
    // Work bottom-up
    for (int row = triangle.size() - 2; row >= 0; row--) {
        for (int col = 0; col < triangle[row].size(); col++) {
            triangle[row][col] += min(triangle[row+1][col], triangle[row+1][col+1]);
        }
    }
    return triangle[0][0];
}

#include "assert.hpp"

int main() {
    vector<vector<int>> triangle;

    triangle = {{2},{3,4},{6,5,7},{4,1,8,3}};
    ASSERT_EQ(minimumTotal(triangle), 11);
}