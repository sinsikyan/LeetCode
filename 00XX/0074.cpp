#include <vector>

using namespace std;

bool searchVector(vector<int>& vec, int target, int start, int end) {
    int mid = (start + end) /2;
    if (vec[mid] == target) return true;
    if (start+1 == end) return false;

    if (target < vec[mid]) {
        return searchVector(vec, target, start, mid);
    } else {
        return searchVector(vec, target, mid, end);
    }
}

bool searchMatrix(vector<vector<int>>& matrix, int target, int start, int end) {
    int mid = (start + end) /2;
    if (start+1 == end) {
        return searchVector(matrix[mid], target, 0, matrix[mid].size());
    }
    if (target < matrix[mid].front()) {
        if (mid == 0) return false;
        return searchMatrix(matrix, target, start, mid);
    }
    if (matrix[mid].back() < target) {
        if (mid+1 == matrix.size()) return false;
        return searchMatrix(matrix, target, mid, end);
    }

    return searchVector(matrix[mid], target, 0, matrix[mid].size());
}

bool searchMatrix(vector<vector<int>>& matrix, int target) {
    return searchMatrix(matrix, target, 0, matrix.size());
}

#include "assert.hpp"

int main() {
    vector<int> vec = {1, 3, 5, 7};
    ASSERT_TRUE(searchVector(vec, 1, 0, vec.size()));
    ASSERT_FALSE(searchVector(vec, 0, 0, vec.size()));
    ASSERT_FALSE(searchVector(vec, 8, 0, vec.size()));

    vector<vector<int>>matrix = {{1,3,5,7},{10,11,16,20},{23,30,34,60}};
    ASSERT_TRUE(searchMatrix(matrix, 3, 0, matrix.size()));
    ASSERT_FALSE(searchMatrix(matrix, 13, 0, matrix.size()));

    matrix = {{1}, {3}};
    ASSERT_FALSE(searchMatrix(matrix, 2, 0, matrix.size()));
}