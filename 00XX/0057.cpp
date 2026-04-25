#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
    vector<vector<int>> ans;
    int i = 0;
    int n = intervals.size();

    // Add all intervals before newInterval
    while (i < n && intervals[i][1] < newInterval[0]) {
        ans.push_back(intervals[i]);
        ++i;
    }

    // Merge overlapping intervals
    while (i < n && intervals[i][0] <= newInterval[1]) {
        newInterval[0] = min(newInterval[0], intervals[i][0]);
        newInterval[1] = max(newInterval[1], intervals[i][1]);
        ++i;
    }
    ans.push_back(newInterval);

    // Add remaining intervals
    while (i < n) {
        ans.push_back(intervals[i]);
        ++i;
    }

    return ans;
}

#include "assert.hpp"

int main() {
    vector<vector<int>> intervals;
    vector<int> newInterval;
    vector<vector<int>> expected;

    intervals = { {1,3},{6,9} };
    newInterval = { 2,5 };
    expected = { {1,5},{6,9} };
    ASSERT_EQ(insert(intervals, newInterval), expected);

    intervals = { {1,2},{3,5},{6,7},{8,10},{12,16} };
    newInterval = { 4,8 };
    expected = { {1,2},{3,10},{12,16} };
    ASSERT_EQ(insert(intervals, newInterval), expected);

    intervals = {};
    newInterval = { 5,7 };
    expected = { {5,7} };
    ASSERT_EQ(insert(intervals, newInterval), expected);

    intervals = { {1,5} };
    newInterval = { 2,3 };
    expected = { {1,5} };
    ASSERT_EQ(insert(intervals, newInterval), expected);

    intervals = { {1,5} };
    newInterval = { 6,8 };
    expected = { {1,5},{6,8} };
    ASSERT_EQ(insert(intervals, newInterval), expected);
}