#include <vector>
using namespace std;

vector<int> spiralOrder(vector<vector<int>>& matrix) {  
	vector<int> spiral;  
	int m = matrix.size();  
	int n = matrix[0].size();  
	  
	int left = 0;  
	int top = 0;  
	int right = n-1;  
	int down = m-1;  
	  
	while(spiral.size() < m*n) {  
		// Go right  
		for(int i = left; i <= right; ++i) {  
			spiral.push_back(matrix[top][i]);  
		}  
		++top;  
		  
		// Go down  
		for(int i = top; i <= down; ++i) {  
			spiral.push_back(matrix[i][right]);  
		}  
		--right;  
		  
		// Go left  
		for(int i = right; i >= left; --i) {  
			spiral.push_back(matrix[down][i]);  
		}  
		--down;  
		  
		// Go up  
		for(int i = down; i >= top; --i) {  
			spiral.push_back(matrix[i][left]);  
		}  
		++left;  
	}  
	spiral.resize(m*n);  
	return spiral;  
}

#include "assert.hpp"

int main() {
    {
        vector<vector<int>> matrix = {
            {1, 2, 3},
            {4, 5, 6},
            {7, 8, 9}
        };
        vector<int> expected = {1, 2, 3, 6, 9, 8, 7, 4, 5};
        ASSERT_EQ(spiralOrder(matrix), expected);
    }
    {
        vector<vector<int>> matrix = {
            {1, 2, 3, 4},
            {5, 6, 7, 8},
            {9,10,11,12}
        };
        vector<int> expected = {1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7};
        ASSERT_EQ(spiralOrder(matrix), expected);
    }
    return 0;
}