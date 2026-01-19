#include <vector>
#include <algorithm>
using namespace std;

int findMinArrowShots(vector<vector<int>>& points) {
	sort(points.begin(), points.end());
	if(points.size()==0) return 0;

	int arrow = points[0][1], count=1;
	for(int i=1;i<points.size();i++){
		if(arrow<points[i][0]){
			count++;
			arrow = points[i][1];
		}else if(arrow>points[i][1]){
			arrow = points[i][1];
		}
	}
	return count;
}

#include "assert.hpp"

int main() {
    {
        vector<vector<int>> points = { {10,16},{2,8},{1,6},{7,12} };
        ASSERT_EQ(findMinArrowShots(points), 2);
    }
    {
        vector<vector<int>> points = { {1,2},{3,4},{5,6},{7,8} };
        ASSERT_EQ(findMinArrowShots(points), 4);
    }
    {
        vector<vector<int>> points = { {1,2},{2,3},{3,4},{4,5} };
        ASSERT_EQ(findMinArrowShots(points), 2);
    }
    return 0;
}