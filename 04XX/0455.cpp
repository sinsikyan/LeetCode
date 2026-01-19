#include <vector>
#include <algorithm>
using namespace std;

int findContentChildren(vector<int>& g, vector<int>& s) {
    sort(g.begin(), g.end());
    sort(s.begin(), s.end());
    int gi =0, si =0, ans =0;      
    while(gi< g.size() && si< s.size()){
        if(g[gi]  <= s[si]){
            ans++;
            gi++;
            si++;
        }else{
            si++;
        }
    }
    return ans;
}

#include "assert.hpp"

int main() {
    {
        vector<int> g = {1,2,3}, s = {1,1};
        ASSERT_EQ(findContentChildren(g, s), 1);
    }
    {
        vector<int> g = {1,2}, s = {1,2,3};
        ASSERT_EQ(findContentChildren(g, s), 2);
    }
    {
        vector<int> g = {10,9,8,7}, s = {5,6,7,8};
        ASSERT_EQ(findContentChildren(g, s), 2);
    }
    return 0;
}