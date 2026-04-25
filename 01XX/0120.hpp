#include <vector>
#include "assert.hpp"
using namespace std;

int minimumTotal(vector<vector<int>>& triangle);

int main() {
    vector<vector<int>> triangle;

    triangle = {{2},{3,4},{6,5,7},{4,1,8,3}};
    ASSERT_EQ(minimumTotal(triangle), 11);
}