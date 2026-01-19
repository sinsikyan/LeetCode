#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> merge(vector<vector<int>>& intervals) {
	sort(intervals.begin(), intervals.end());

    vector<vector<int>> ans = {intervals[0]};
    for(int i=1;i<intervals.size();i++){
        if(ans[ans.size()-1][1]>=intervals[i][0])
            ans[ans.size()-1][1] = max(ans[ans.size()-1][1],intervals[i][1]);
        else
            ans.push_back(intervals[i]);
    }

	return ans;
}

#include "assert.hpp"

int main() {
    {
        vector<vector<int>> intervals = {{1,3},{2,6},{8,10},{15,18}};
        vector<vector<int>> expected = {{1,6},{8,10},{15,18}};
        ASSERT_EQ(merge(intervals), expected);
    }
    {
        vector<vector<int>> intervals = {{1,4},{4,5}};
        vector<vector<int>> expected = {{1,5}};
        ASSERT_EQ(merge(intervals), expected);
    }
    return 0;
}