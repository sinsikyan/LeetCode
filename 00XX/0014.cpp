#include <vector>
#include <string>
using namespace std;

string longestCommonPrefix(vector<string>& strs) {

	string res="";
	
	
	for(int i=0,j;i<strs[0].size();i++)
	{
		for(j=1;j<strs.size();j++)
		{
			if(strs[j][i]!=strs[0][i])
				return res;
		}    
		res+=strs[0][i];
	}
	return res;
}

#include "assert.hpp"

int main() {
    {
        vector<string> strs1={"flower","flow","flight"};
        ASSERT_EQ(longestCommonPrefix(strs1),"fl");
        
        vector<string> strs2={"dog","racecar","car"};
        ASSERT_EQ(longestCommonPrefix(strs2),"");
        
        vector<string> strs3={"interspecies","interstellar","interstate"};
        ASSERT_EQ(longestCommonPrefix(strs3),"inters");
        
        vector<string> strs4={"throne","dungeon"};
        ASSERT_EQ(longestCommonPrefix(strs4),"");
        
        vector<string> strs5={"throne","throne"};
        ASSERT_EQ(longestCommonPrefix(strs5),"throne");
    }
    return 0;
}