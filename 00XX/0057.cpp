#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
	vector<vector<int>> ans;

	for (int i = 0; i < intervals.size();i++) {
		if (newInterval[1] < intervals[i][0]) {
			ans.push_back(newInterval);
			ans.insert(ans.end(), intervals.begin() + i, intervals.end());
			return ans;
		}
		else if (newInterval[0] > intervals[i][1]) {
			ans.push_back(intervals[i]);
		}
		else
			newInterval = { min(newInterval[0],intervals[i][0]), max(newInterval[1], intervals[i][1]) };
	}
	
	ans.push_back(newInterval);
	return ans;
}

#include "assert.hpp"

int main() {
    {
        vector<vector<int>> intervals = { {1,3},{6,9} };
        vector<int> newInterval = { 2,5 };
        vector<vector<int>> expected = { {1,5},{6,9} };
        ASSERT_EQ(insert(intervals, newInterval), expected);
    }
    {
        vector<vector<int>> intervals = { {1,2},{3,5},{6,7},{8,10},{12,16} };
        vector<int> newInterval = { 4,8 };
        vector<vector<int>> expected = { {1,2},{3,10},{12,16} };
        ASSERT_EQ(insert(intervals, newInterval), expected);
    }
    {
        vector<vector<int>> intervals = {};
        vector<int> newInterval = { 5,7 };
        vector<vector<int>> expected = { {5,7} };
        ASSERT_EQ(insert(intervals, newInterval), expected);
    }
    {
        vector<vector<int>> intervals = { {1,5} };
        vector<int> newInterval = { 2,3 };
        vector<vector<int>> expected = { {1,5} };
        ASSERT_EQ(insert(intervals, newInterval), expected);
    }
    {
        vector<vector<int>> intervals = { {1,5} };
        vector<int> newInterval = { 6,8 };
        vector<vector<int>> expected = { {1,5},{6,8} };
        ASSERT_EQ(insert(intervals, newInterval), expected);
    }
    return 0;
}