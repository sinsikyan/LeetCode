#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int getBoard(vector<vector<int>>& board, int i) {
    i--;
    int row =i/board.size();
    int col =i%board.size();
    return board[row][col];
}

int snakesAndLadders(vector<vector<int>>& board) {
    reverse(board.begin(), board.end());
    for (int i=1; i<board.size(); i+=2)
        reverse(board[i].begin(), board[i].end());
    int bend =board.size()*board.size();
    vector<bool> visited(1+bend); visited[1] =true;
    queue<int> q; q.push(1);
    int step =0;
    while (!q.empty()) {
        step++;
        int s =q.size();
        while(s--) {
            int n =q.front();
            q.pop();
            for (int i=n+1; i<=n+6; i++) {
                int p = getBoard(board, i);
                if (p==-1) p=i;
                if (p==bend) return step;
                if (!visited[p]) {
                    q.push(p);
                    visited[p] =true;
                }
            }
        }
    }
    return -1;
}

#include "assert.hpp"

int main() {
    {
        vector<vector<int>> board = {
            {-1,-1,-1,-1,-1,-1},
            {-1,-1,-1,-1,-1,-1},
            {-1,-1,-1,-1,-1,-1},
            {-1,35,-1,-1,13,-1},
            {-1,-1,-1,-1,-1,-1},
            {-1,15,-1,-1,-1,-1}
        };
        ASSERT_EQ(snakesAndLadders(board), 4);
    }
    {
        vector<vector<int>> board = {
            { -1, -1 },
            { -1, 3 }
        };
        ASSERT_EQ(snakesAndLadders(board), 1);
    }
    return 0;
}