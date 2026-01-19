#include <vector>
#include <string>
using namespace std;

vector<string> summaryRanges(vector<int>& nums) {
	if(nums.size()==0) return {};

	int start=0;

	auto makeline = [&](int s, int e)->string{
		if(s==e){
			return to_string(nums[s]);
		}else{
			string line = to_string(nums[s]);
			line.append("->");
			line.append(to_string(nums[e]));
			return line;
		}
	};

	vector<string> ans;
	for(int i=1;i<nums.size();i++){
		if(nums[i-1]+1 != nums[i]){
			ans.push_back(makeline(start,i-1));
			start = i;
		}
	}
	ans.push_back(makeline(start,nums.size()-1));

	return ans;
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {0, 1, 2, 4, 5, 7};
        vector<string> expected = {"0->2", "4->5", "7"};
        ASSERT_EQ(summaryRanges(nums), expected);
    }
    {
        vector<int> nums = {0, 2, 3, 4, 6, 8, 9};
        vector<string> expected = {"0", "2->4", "6", "8->9"};
        ASSERT_EQ(summaryRanges(nums), expected);
    }
    {
        vector<int> nums = {};
        vector<string> expected = {};
        ASSERT_EQ(summaryRanges(nums), expected);
    }
    {
        vector<int> nums = {-1};
        vector<string> expected = {"-1"};
        ASSERT_EQ(summaryRanges(nums), expected);
    }
    {
        vector<int> nums = {0};
        vector<string> expected = {"0"};
        ASSERT_EQ(summaryRanges(nums), expected);
    }
    return 0;
}