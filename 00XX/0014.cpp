#include <vector>
#include <string>
using namespace std;

string longestCommonPrefix(vector<string>& strs) {
	string res="";
	
	for(int i=0,j;i<strs[0].size();i++) {
		for(j=1;j<strs.size();j++) {
			if(strs[j][i]!=strs[0][i]) return res;
		}    
		res+=strs[0][i];
	}
	return res;
}

#include "assert.hpp"

int main() {
    vector<string> strs;

    strs={"flower","flow","flight"};
    ASSERT_EQ(longestCommonPrefix(strs),"fl");
        
    strs={"dog","racecar","car"};
    ASSERT_EQ(longestCommonPrefix(strs),"");
    
    strs={"interspecies","interstellar","interstate"};
    ASSERT_EQ(longestCommonPrefix(strs),"inters");
    
    strs={"throne","dungeon"};
    ASSERT_EQ(longestCommonPrefix(strs),"");
    
    strs={"throne","throne"};
    ASSERT_EQ(longestCommonPrefix(strs),"throne");
}