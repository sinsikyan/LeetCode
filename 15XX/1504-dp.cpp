#include <vector>
#include <unordered_map>
using namespace std;

void numSubmat_dp(
    int r, int c,
    vector<vector<int>>& mat,
    unordered_map<int, unordered_map<int,int>>& dp
) {
    if (r==0 or c==0) return;
    if (dp.contains(r) and dp[r].contains(c)) return;

    auto allOne = [&](int y, int x) {
        for (int i=y; i<y+r; i++) {
            for (int j=x; j<x+c; j++) {
                if (mat[i][j]==0) {
                    return false;
                }
            }
        }
        return true;
    };

    int count =0;
    for (int i=0; i+r<=mat.size(); i++) {
        for (int j=0; j+c<=mat[0].size(); j++) {
            if (allOne(i, j)) count++;
        }
    }
    numSubmat_dp(r-1, c, mat, dp);
    numSubmat_dp(r, c-1, mat, dp);
    dp[r][c] = count;
}

int numSubmat(vector<vector<int>>& mat) {
    unordered_map<int, unordered_map<int,int>> dp;
    numSubmat_dp(mat.size(), mat[0].size(), mat, dp);
    int count = 0;
    for (auto rows: dp) {
        for (auto item: rows.second) {
            count += item.second;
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