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
    ASSERT_EQ(simplifyPath("/home/"), "/home");
    ASSERT_EQ(simplifyPath("/../"), "/");
    ASSERT_EQ(simplifyPath("/home//foo/"), "/home/foo");
    ASSERT_EQ(simplifyPath("/a/./b/../../c/"), "/c");
    ASSERT_EQ(simplifyPath("/a/../../b/../c//.//"), "/c");
    ASSERT_EQ(simplifyPath("/a//b////c/d//././/.."), "/a/b/c");
}