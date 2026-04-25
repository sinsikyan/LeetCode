#include <vector>
#include <string>
using namespace std;

bool backtracking(
    int i, int j, int index,
    vector<vector<char>>& board, 
    string& word
) {
    
    if (index==word.size()) return true;
    if (i<0 or i>=board.size()) return false;
    if (j<0 or j>=board[i].size()) return false;
    if (board[i][j]!=word[index]) return false;
    
    char temp =board[i][j];
    board[i][j] ='*';
    bool result = backtracking(i-1, j, index+1, board, word)
        or backtracking(i+1, j, index+1, board, word)
        or backtracking(i, j-1, index+1, board, word)
        or backtracking(i, j+1, index+1, board, word);
    board[i][j] =temp;
    return result;
}

bool exist(vector<vector<char>>& board, string word) {
    for (int i=0; i<board.size(); i++)
    for (int j=0; j<board[i].size(); j++) {
        if (backtracking(i, j, 0, board, word)) return true;
    }
    return false;
}

#include "assert.hpp"

int main() {
    vector<vector<char>> board;

    board = {
        {'A','B','C','E'},
        {'S','F','C','S'},
        {'A','D','E','E'}
    };
    ASSERT_TRUE(exist(board, "ABCCED"));

    board = {
        {'A','B','C','E'},
        {'S','F','C','S'},
        {'A','D','E','E'}
    };
    ASSERT_TRUE(exist(board, "SEE"));

    board = {
        {'A','B','C','E'},
        {'S','F','C','S'},
        {'A','D','E','E'}
    };
    ASSERT_FALSE(exist(board, "ABCB"));
}