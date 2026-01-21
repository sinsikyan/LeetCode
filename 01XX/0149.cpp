#include <vector>
#include <unordered_map>
using namespace std;

double slope(vector<int>& point1, vector<int> point2) {
    if (point1[0]-point2[0] == 0) return 1.0 / 0.0;
    return (double)(point1[1]-point2[1]) / (point1[0]-point2[0]);
}

int maxPoints(vector<vector<int>>& points) {
    int maxLen =1;
    for (int i=0; i<points.size()-1; i++) {
        unordered_map<double, int> slopes;
        for (int j=i+1; j<points.size(); j++) {
            double m =slope(points[i], points[j]);
            if (slopes.contains(m)) {
                slopes[m]++;
            } else {
                slopes[m] = 2;
            }
        }

        for (auto& [slope, count]: slopes) {
            maxLen = max(maxLen, count);
        }        
    }
    return maxLen;
}

#include "assert.hpp"

int main() {
    vector<vector<int>> points;

    points = {{0,1},{0,0},{0,4},{0,-2},{0,-1},{0,3},{0,-4}};
    ASSERT_EQ(maxPoints(points), 7); 
    points = {{0,0},{4,5},{7,8},{8,9},{5,6},{3,4},{1,1}};
    ASSERT_EQ(maxPoints(points), 5);
    points = {{1,1}, {2,2}, {3,3}};
    ASSERT_EQ(maxPoints(points), 3);
    points = {{1,1}, {3,2}, {5,3}, {4,1}, {2,3}, {1,4}};
    ASSERT_EQ(maxPoints(points), 4);
    points = {{0,0}};
    ASSERT_EQ(maxPoints(points), 1);
}