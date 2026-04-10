#include <vector>
using namespace std;

int numSubmat(vector<vector<int>>& mat) {
    int count =0;
    for (int i=0; i<mat.size(); i++) {
        for (int j=0; j<mat[0].size(); j++) {
            if (mat[i][j]==0) continue;
            int top = i>0 ? mat[i-1][j] : 0;
            int left = j>0 ? mat[i][j-1] : 0;
            int top_left = i>0 and j>0 ? mat[i-1][j-1] : 0;
            mat[i][j] += top + left + top_left;
            count += mat[i][j];
        }
    }
    return count;
}

#include "assert.hpp"

int main() {
    vector<vector<int>> mat;

    mat = {
        {1,0,1},
        {1,1,0},
        {1,1,0}
    };
    ASSERT_EQ(numSubmat(mat), 13);
    // time limit exceeded
}