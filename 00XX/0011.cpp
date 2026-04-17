#include <vector>
#include <climits>
using namespace std;

int maxArea(vector<int>& height) {
	int left=0,right=height.size()-1;
	int minHeight=INT_MAX,maxVol=0;

	while(left<right){
		minHeight=min(height[left],height[right]);
		maxVol=max(maxVol,minHeight*(right-left));
		height[left]<height[right] ? left++:right--;
	}
	return maxVol;
}

#include "assert.hpp"

int main() {
    vector<int> height;

    height = {1,8,6,2,5,4,8,3,7};
    ASSERT_EQ(maxArea(height), 49);

    height = {1,1};
    ASSERT_EQ(maxArea(height), 1);

    height = {4,3,2,1,4};
    ASSERT_EQ(maxArea(height), 16);

    height = {1,2,1};
    ASSERT_EQ(maxArea(height), 2);
}