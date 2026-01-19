#include <vector>
using namespace std;

void algo(
    int index, int sum, 
    vector<vector<int>>& result, 
    vector<int>& current,
    vector<int>& candidates,
    int target
) {
    if (index==candidates.size()) return;
    do {
        algo(index+1, sum, result, current, candidates, target);
        sum+=candidates[index];
        current.push_back(candidates[index]);
    } while (sum < target);
    if (sum == target) result.push_back(current);
    while (!current.empty() && current.back()==candidates[index]) current.pop_back();
}

vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
    vector<vector<int>> result;
    vector<int> current;
    int sum =0;
    algo(0, sum, result, current, candidates, target);
    return result;
}

#include "assert.hpp"

int main() {
    {
        vector<int> candidates = {2,3,6,7};
        int target = 7;
        vector<vector<int>> expected = {
            {7},
            {2,2,3}
        };
        ASSERT_EQ(combinationSum(candidates, target), expected);
    }
    {
        vector<int> candidates = {2,3,5};
        int target = 8;
        vector<vector<int>> expected = {
            { 3, 5 },
            { 2, 3, 3 },
            { 2, 2, 2, 2 } 
        };
        ASSERT_EQ(combinationSum(candidates, target), expected);
    }
    {
        vector<int> candidates = {2};
        int target = 1;
        vector<vector<int>> expected = {
        };
        ASSERT_EQ(combinationSum(candidates, target), expected);
    }
    return 0;
}