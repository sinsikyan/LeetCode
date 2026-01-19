#include <vector>
using namespace std;

void setZeroes(vector<vector<int>>& matrix) {
	int m = matrix.size(), n = matrix[0].size();
	bool firstRowZero = false, firstColZero = false;

	// Check if first row has any zeros
	for (int j = 0; j < n; ++j)
		if (matrix[0][j] == 0) firstRowZero = true;

	// Check if first column has any zeros
	for (int i = 0; i < m; ++i)
		if (matrix[i][0] == 0) firstColZero = true;

	// Use first row and column as markers
	for (int i = 1; i < m; ++i)
		for (int j = 1; j < n; ++j)
			if (matrix[i][j] == 0) {
				matrix[i][0] = 0;
				matrix[0][j] = 0;
			}

	// Zero out cells based on markers
	for (int i = 1; i < m; ++i)
		for (int j = 1; j < n; ++j)
			if (matrix[i][0] == 0 || matrix[0][j] == 0)
				matrix[i][j] = 0;

	// Zero out first row if needed
	if (firstRowZero)
		for (int j = 0; j < n; ++j)
			matrix[0][j] = 0;

	// Zero out first column if needed
	if (firstColZero)
		for (int i = 0; i < m; ++i)
			matrix[i][0] = 0;
}

#include "assert.hpp"

int main() {
    {
        vector<vector<int>> matrix = {
            {1, 1, 1},
            {1, 0, 1},
            {1, 1, 1}
        };
        vector<vector<int>> expected = {
            {1, 0, 1},
            {0, 0, 0},
            {1, 0, 1}
        };
        setZeroes(matrix);
        ASSERT_EQ(matrix, expected);
    }
    {
        vector<vector<int>> matrix = {
            {0, 1, 2, 0},
            {3, 4, 5, 2},
            {1, 3, 1, 5}
        };
        vector<vector<int>> expected = {
            {0, 0, 0, 0},
            {0, 4, 5, 0},
            {0, 3, 1, 0}
        };
        setZeroes(matrix);
        ASSERT_EQ(matrix, expected);
    }
    return 0;
}