#include <vector>
#include "nodes.hpp"
#define Node QuadNode
using namespace std;

bool isUniform(vector<vector<int>>& grid, int x, int y, int size) {
	int val = grid[x][y];
	for (int i = x; i < x + size; ++i) {
		for (int j = y; j < y + size; ++j) {
			if (grid[i][j] != val) return false;
		}
	}
	return true;
}

Node* build(vector<vector<int>>& grid, int x, int y, int size) {
	if (isUniform(grid, x, y, size)) {
		return new Node(grid[x][y], true);
	}

	int half = size / 2;
	Node* topLeft = build(grid, x, y, half);
	Node* topRight = build(grid, x, y + half, half);
	Node* bottomLeft = build(grid, x + half, y, half);
	Node* bottomRight = build(grid, x + half, y + half, half);

	return new Node(true, false, topLeft, topRight, bottomLeft, bottomRight);
}

Node* construct(vector<vector<int>>& grid) {
	return build(grid, 0, 0, grid.size());
}

#include "assert.hpp"

int main() {
    vector<vector<int>> grid;

    grid = {
        {0, 0, 1, 1},
        {0, 0, 1, 1},
        {1, 1, 0, 0},
        {1, 1, 0, 0}
    };
    ASSERT_CLONE(construct(grid), Node::fromMatrix({{0,1}, {1,0}}));

    grid = {
        {1, 1},
        {1, 1}
    };
    ASSERT_CLONE(construct(grid), new Node(1));
}