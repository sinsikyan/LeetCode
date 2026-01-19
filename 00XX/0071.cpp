#include <bits/stdc++.h>
using namespace std;

string simplifyPath(string path) {
	stack<string> mem;

	int start = 0;
	for (int i = 0; i <= path.length(); i++) {
		if ( (path[i]=='/' && i-start != 0) || i==path.length() ){	
			string str = path.substr(start, i - start);
			start = i;

			if (str == "/")  continue;
			if (str == "/.") continue;
			if (str == "/..") { 
				if (!mem.empty()) mem.pop(); 
			}
			else mem.push(str);
		}
	}
	//mem.push_back(path.substr(start, path.length() - start));

	string ans;
	while (!mem.empty()) {
		string str = mem.top();
		mem.pop();

		if (str[0] != '/') str = '/' + str;
		if (str.back() == '/') str.pop_back();

		ans = str + ans;
	}

    if(ans == ""){return "/";}
	return ans;
}

#include "assert.hpp"

int main() {
    {
        string path = "/home/";
        ASSERT_EQ(simplifyPath(path), "/home");
    }
    {
        string path = "/../";
        ASSERT_EQ(simplifyPath(path), "/");
    }
    {
        string path = "/home//foo/";
        ASSERT_EQ(simplifyPath(path), "/home/foo");
    }
    {
        string path = "/a/./b/../../c/";
        ASSERT_EQ(simplifyPath(path), "/c");
    }
    {
        string path = "/a/../../b/../c//.//";
        ASSERT_EQ(simplifyPath(path), "/c");
    }
    {
        string path = "/a//b////c/d//././/..";
        ASSERT_EQ(simplifyPath(path), "/a/b/c");
    }
    return 0;
}