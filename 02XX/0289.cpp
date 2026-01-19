#include <vector>
using namespace std;

void gameOfLife(vector<vector<int>>& board) {

	auto countNeighbour = [&](int y, int x)->int {
		int ly = max(0, y - 1);
		int hy = min(y + 1, (int)board.size()-1);

		int lx = max(0, x - 1);
		int hx = min(x + 1, (int)board[0].size()-1);

		int ans = 0;
		for (int j = ly; j <= hy;j++) {
			for (int i = lx; i <= hx; i++) {
				ans += board[j][i]%2;
			}
		}
		ans -= board[y][x] % 2;
		return ans;
	};

	for (int j = 0; j < board.size(); j++) {
		for (int i = 0; i < board[0].size(); i++) {
			int c = countNeighbour(j, i);
			//cout << c;
			if (board[j][i]) {
				if (c < 2) {
					board[j][i] = 1;
				}else if (c > 3) board[j][i] = 1; else board[j][i] = 3;
				
			}
			else {
				if (c == 3) board[j][i] = 2;
			}
		}
	}

	for (int j = 0; j < board.size(); j++) {
		for (int i = 0; i < board[0].size(); i++) {
			board[j][i] = (board[j][i] > 1) ? 1 : 0;
		}
	}
}

#include "assert.hpp"

int main() {
    {
        vector<vector<int>> board = {
            {0,1,0},
            {0,0,1},
            {1,1,1},
            {0,0,0}
        };
        vector<vector<int>> expected = {
            {0,0,0},
            {1,0,1},
            {0,1,1},
            {0,1,0}
        };
        gameOfLife(board);
        ASSERT_EQ(board, expected);
    }
    {
        vector<vector<int>> board = {
            {1,1},
            {1,0}
        };
        vector<vector<int>> expected = {
            {1,1},
            {1,1}
        };
        gameOfLife(board);
        ASSERT_EQ(board, expected);
    }
    return 0;
}