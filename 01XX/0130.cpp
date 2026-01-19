#include <vector>
using namespace std;

void dfs(int h, int w, vector<vector<char>>& board) {
	if (h<0 or h>=board.size() or w<0 or w>=board[0].size() or board[h][w]=='X') return;

	if (board[h][w]=='O') {
		board[h][w] ='M';
		dfs(h-1, w, board);;
		dfs(h+1, w, board);
		dfs(h, w-1, board);
		dfs(h, w+1, board);
	}
}

void solve(vector<vector<char>>& board) {
	for (int i=0; i<board[0].size(); i++) {
		dfs(0,i, board);
		dfs(board.size()-1, i, board);
	}
	for (int i=0; i<board.size(); i++){
		dfs(i,0, board);
		dfs(i,board[0].size()-1, board);
	}
	for (int i=0; i<board.size(); i++)
		for (int j=0; j<board[0].size(); j++) {
			if (board[i][j]=='O') board[i][j]='X';
			if (board[i][j]=='M') board[i][j]='O';
		}
}

#include "assert.hpp"

int main() {
    {
        vector<vector<char>> board = {
            {'X', 'X', 'X', 'X'},
            {'X', 'O', 'O', 'X'},
            {'X', 'X', 'O', 'X'},
            {'X', 'O', 'X', 'X'}
        };
        solve(board);
        vector<vector<char>> expected = {
            {'X', 'X', 'X', 'X'},
            {'X', 'X', 'X', 'X'},
            {'X', 'X', 'X', 'X'},
            {'X', 'O', 'X', 'X'}
        };
        ASSERT_EQ(board, expected);
    }
    {
        vector<vector<char>> board = {
            {'X'}
        };
        solve(board);
        vector<vector<char>> expected = {
            {'X'}
        };
        ASSERT_EQ(board, expected);
    }
    {
        vector<vector<char>> board = {
            {'O', 'O'},
            {'O', 'O'}
        };
        solve(board);
        vector<vector<char>> expected = {
            {'O', 'O'},
            {'O', 'O'}
        };
        ASSERT_EQ(board, expected);
    }
    return 0;
}