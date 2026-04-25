#include <vector>
#include <unordered_set>
using namespace std;

int longestConsecutive(vector<int>& nums) {
    unordered_set<int> numSet(nums.begin(), nums.end());
    int longest = 0;

    for (int num : numSet) {
        if (numSet.find(num - 1) == numSet.end()) { // start of a sequence
            int currentNum = num;
            int currentStreak = 1;

            while (numSet.count(currentNum + 1)) {
                currentNum++;
                currentStreak++;
            }
            longest = max(longest, currentStreak);
        }
    }

    return longest;
}

#include "assert.hpp"

int main() {
	vector<int> nums;

	nums = {100, 4, 200, 1, 3, 2};
	ASSERT_EQ(longestConsecutive(nums), 4);
    
	nums = {0, 3, 7, 2, 5, 8, 4, 6, 0, 1};
	ASSERT_EQ(longestConsecutive(nums), 9);

	nums = {};
	ASSERT_EQ(longestConsecutive(nums), 0);

	nums = {1,2,0,1};
	ASSERT_EQ(longestConsecutive(nums), 3);
}