#include <vector>
#include <unordered_map>
#include "assert.hpp"
using namespace std;

int numSubmat(vector<vector<int>>& mat);

#include "assert.hpp"

int main() {
    vector<vector<int>> mat;

    mat = {
        {1,0,1},
        {1,1,0},
        {1,1,0}
    };
    ASSERT_EQ(numSubmat(mat), 13);
    // time limit exceeded
}