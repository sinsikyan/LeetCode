#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int snakesAndLadders(vector<vector<int>>& board) {
    reverse(board.begin(), board.end());
    for (int i = 1; i < board.size(); i += 2)
        reverse(board[i].begin(), board[i].end());

    int n = board.size();
    int bend = n * n;
    vector<bool> visited(1 + bend);
    visited[1] = true;

    queue<int> q;
    q.push(1);
    int step = 0;

    while (!q.empty()) {
        step++;
        int s = q.size();
        while (s--) {
            int cur = q.front();
            q.pop();
            for (int next = cur + 1; next <= cur + 6 && next <= bend; next++) {
                // Inline getBoard
                int idx = next - 1;
                int row = idx / n;
                int col = idx % n;
                int p = board[row][col];

                if (p == -1) p = next;
                if (p == bend) return step;
                if (!visited[p]) {
                    visited[p] = true;
                    q.push(p);
                }
            }
        }
    }
    return -1;
}


#include "assert.hpp"

int main() {
    vector<vector<int>> board;

    board = {
        {-1,-1,-1,-1,-1,-1},
        {-1,-1,-1,-1,-1,-1},
        {-1,-1,-1,-1,-1,-1},
        {-1,35,-1,-1,13,-1},
        {-1,-1,-1,-1,-1,-1},
        {-1,15,-1,-1,-1,-1}
    };
    ASSERT_EQ(snakesAndLadders(board), 4);

    board = {
        { -1, -1 },
        { -1, 3 }
    };
    ASSERT_EQ(snakesAndLadders(board), 1);
}