#include <vector>
#include <algorithm>
using namespace std;

void rotate(vector<vector<int>>& matrix) {
   // transpose
   for(int i=0; i<matrix.size(); i++){
	for(int j=i+1; j<matrix[0].size(); j++){
		swap(matrix[i][j], matrix[j][i]);
	}
   }
   // reverse
   for(auto& row: matrix){
	reverse(row.begin(), row.end());
   }
}

#include "assert.hpp"

int main() {
    {
        vector<vector<int>> matrix = {
            {1, 2, 3},
            {4, 5, 6},
            {7, 8, 9}
        };
        vector<vector<int>> expected = {
            {7, 4, 1},
            {8, 5, 2},
            {9, 6, 3}
        };
        rotate(matrix);
        ASSERT_EQ(matrix, expected);
    }
    {
        vector<vector<int>> matrix = {
            {5, 1, 9,11},
            {2, 4, 8,10},
            {13, 3, 6, 7},
            {15,14,12,16}
        };
        vector<vector<int>> expected = {
            {15,13, 2, 5},
            {14, 3, 4, 1},
            {12, 6, 8, 9},
            {16, 7,10,11}
        };
        rotate(matrix);
        ASSERT_EQ(matrix, expected);
    }
    return 0;
}