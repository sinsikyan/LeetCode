#include <vector>
#include <algorithm>
using namespace std;

void backtrack(
    int start, int sum,
    vector<vector<int>>& result,
    vector<int>& current,
    vector<int>& candidates,
    int target
) {
    if (sum == target) {
        result.push_back(current);
        return;
    }
    for (int i = start; i < candidates.size(); ++i) {
        if (sum + candidates[i] > target) break; // prune
        current.push_back(candidates[i]);
        backtrack(i, sum + candidates[i], result, current, candidates, target);
        current.pop_back();
    }
}

vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
    sort(candidates.begin(), candidates.end());
    vector<vector<int>> result;
    vector<int> current;
    backtrack(0, 0, result, current, candidates, target);
    return result;
}

#include "assert.hpp"


int main() {
    vector<int> candidates;
    vector<vector<int>> expected;

    candidates = {2,3,6,7};
    expected = {
        {2,2,3},
        {7}
    };
    ASSERT_EQ(combinationSum(candidates, 7), expected);
    
    candidates = {2,3,5};
    expected = {
        {2, 2, 2, 2},
        {2, 3, 3},
        {3, 5},
    };
    ASSERT_EQ(combinationSum(candidates, 8), expected);

    candidates = {2};
    expected = {};
    ASSERT_EQ(combinationSum(candidates, 1), expected);
}