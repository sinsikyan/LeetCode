#include <bits/stdc++.h>
using namespace std;

int digsqrsum(int i){
	if(i==0) return 0;
	return pow((i%10),2)+digsqrsum(i/10);
}

bool isHappy(int n) {
	unordered_set<int> rec;
	int tmp = n;

	do{
		if(rec.contains(tmp)) return false;
		rec.insert(tmp);
		tmp = digsqrsum(tmp);
	}while(tmp!=1);
	return true;
}

#include "assert.hpp"

int main() {
    ASSERT_TRUE(isHappy(19));
    ASSERT_FALSE(isHappy(2));
    return 0;
}