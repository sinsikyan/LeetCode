#include <vector>
using namespace std;

int numSubmat(vector<vector<int>>& mat) {
    int n = mat.size();
    int m = mat[0].size();
    vector<vector<int>> left(n, vector<int>(m, 0));

    // Step 1: compute consecutive ones to the left
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < m; c++) {
            if (mat[r][c] == 1) {
                left[r][c] = (c == 0 ? 1 : left[r][c-1] + 1);
            }
        }
    }

    int ans = 0;
    // Step 2: count submatrices ending at (r,c)
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < m; c++) {
            if (mat[r][c] == 0) continue;
            int minWidth = left[r][c];
            for (int k = r; k >= 0; k--) {
                if (left[k][c] == 0) break;
                minWidth = min(minWidth, left[k][c]);
                ans += minWidth;
            }
        }
    }
    return ans;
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