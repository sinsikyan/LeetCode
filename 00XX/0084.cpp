#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int largestRectangleArea(vector<int>& heights) {
	stack<int> sk;
	int maxArea =0;

	for(int i=0; i<heights.size(); i++){
		while(!sk.empty() and heights[sk.top()]>heights[i]){
			int prev = sk.top();
			sk.pop();
			int width = sk.empty()?i:i-sk.top()-1;
			
			maxArea = max(maxArea, width*heights[prev]);
		}
		sk.push(i);
	}

	while(!sk.empty()){
		int i = sk.top();
		sk.pop();
		int prev = sk.empty()?-1:sk.top();
		maxArea = max(maxArea, (int)(heights.size()-prev-1)*heights[i]);
	}


	return maxArea;
}

#include "assert.hpp"

int main() {
    {
        vector<int> heights = {2,1,5,6,2,3};
        ASSERT_EQ(largestRectangleArea(heights), 10);
    }
    {
        vector<int> heights = {2,4};
        ASSERT_EQ(largestRectangleArea(heights), 4);
    }
    {
        vector<int> heights = {1,1};
        ASSERT_EQ(largestRectangleArea(heights), 2);
    }
    {
        vector<int> heights = {4,2,0,3,2,5};
        ASSERT_EQ(largestRectangleArea(heights), 6);
    }
    {
        vector<int> heights = {1,2,3,4,5};
        ASSERT_EQ(largestRectangleArea(heights), 9);
    }
    return 0;
}