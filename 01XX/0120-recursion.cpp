#include <vector>
using namespace std;

vector<int> minimumTotal(vector<vector<int>>& triangle, int layer) {
    if (layer==0) return triangle[0];
    vector<int> paths = minimumTotal(triangle, layer-1);
    vector<int> newPaths(triangle[layer].size(), __INT_MAX__);

    for (int i=0; i<triangle[layer].size(); i++) {
        int left = i-1>=0 ? paths[i-1] : __INT_MAX__;
        int right = i<paths.size() ? paths[i] : __INT_MAX__;
        int path = min(left, right) + triangle[layer][i];
        newPaths[i] = min(newPaths[i], path);
    }

    return newPaths;
}

int minimumTotal(vector<vector<int>>& triangle) {
    vector<int> paths = minimumTotal(triangle, triangle.size()-1);
    
    int minLen = __INT_MAX__;
    for (int len: paths) {
        minLen = min(minLen, len);
    }
    return minLen;
}

#include "assert.hpp"

int main() {
    vector<vector<int>> triangle;

    triangle = {{2},{3,4},{6,5,7},{4,1,8,3}};
    ASSERT_EQ(minimumTotal(triangle), 11);
}