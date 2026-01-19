#include <vector>
#include <string>
using namespace std;

void algo(
    string& current,
    int n, int c, 
    vector<string>& result
) {
    if(n == 0 and c == 0 ){
        result.push_back(current) ;
        return;
    }

    if(c>0){
        current.push_back(')');
        algo(current , n , c-1, result) ; 
        current.pop_back();
    }

    if(n >0){
        current.push_back('(');
        algo(current , n-1, c+1, result) ; 
        current.pop_back();
    }
}

vector<string> generateParenthesis(int n) {
    vector<string> result;
    string current ="";
    algo(current, n, 0, result);
    return result;
}

#include "assert.hpp"

int main() {
    {
        int n = 3;
        vector<string> expected = {
            "()()()",
            "()(())",
            "(())()",
            "(()())",
            "((()))"
        };
        ASSERT_EQ(generateParenthesis(n), expected);
    }
    {
        int n = 1;
        vector<string> expected = {
            "()"
        };
        ASSERT_EQ(generateParenthesis(n), expected);
    }
    return 0;
}