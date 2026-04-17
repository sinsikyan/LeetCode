#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <iostream>
using namespace std;

struct HashPair {
    std::size_t operator()(const std::pair<int,int>& p) const noexcept {
        // A simple hash combine: XOR + shift
        return std::hash<int>()(p.first) ^ (std::hash<int>()(p.second) << 1);
    }
};

unordered_set<pair<int,int>, HashPair> list_points(vector<vector<int>>& mat) {
    unordered_set<pair<int,int>, HashPair> points;
    for(int i=0; i<mat.size(); i++) {
        for(int j=0; j<mat[i].size(); j++) {
            if (mat[i][j]==1) points.insert(make_pair(i,j));
        }
    }
    return points;
}

int numSubmat(vector<vector<int>>& mat) {
    unordered_map<
        pair<int,int>,
        unordered_set<pair<int,int>, HashPair>,
        HashPair
    > dp;

    for(int i=1; i<=mat.size(); i++) {
        for(int j=1; j<=mat[0].size(); j++) {
            if (i==1 and j==1) dp[make_pair(1,1)] = list_points(mat);
            if (j!=1) {
                // expand right
                for (pair<int,int> point: dp[make_pair(i,j-1)]) {
                    
                    if (dp[make_pair(i,1)].contains(make_pair(point.first, point.second+1))) 
                        dp[make_pair(i,j)].insert(make_pair(point.first, point.second+1));
                }
            } else {
                // expand down
                for (pair<int,int> point: dp[make_pair(i-1,j)]) {
                    if (point.first+1>=mat.size()) continue;
                    if (mat[point.first+1][point.second]==1)
                        dp[make_pair(i,j)].insert(make_pair(point.first+1, point.second));
                }
            }
        }
        //cout << i << endl;
    }

    int count = 0;
    for (const auto& pair: dp){
        auto& points = pair.second;
        count += points.size();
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