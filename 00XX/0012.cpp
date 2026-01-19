#include <string>
using namespace std;

string intToRoman(int num) {
    string o[] = {"","I","II","III","IV","V","VI","VII","VIII","IX"};
    string t[] = {"","X","XX","XXX","XL","L","LX","LXX","LXXX","XC"};
    string h[] = {"","C","CC","CCC","CD","D","DC","DCC","DCCC","CM"};
    string th[]={"","M","MM","MMM"};
    
    return th[num/1000] + h[(num%1000)/100] + t[(num%100)/10] + o[num%10];
}

#include "assert.hpp"

int main() {
    {
        int num = 3;
        ASSERT_EQ(intToRoman(num), "III");
    }
    {
        int num = 4;
        ASSERT_EQ(intToRoman(num), "IV");
    }
    {
        int num = 9;
        ASSERT_EQ(intToRoman(num), "IX");
    }
    {
        int num = 58;
        ASSERT_EQ(intToRoman(num), "LVIII");
    }
    {
        int num = 1994;
        ASSERT_EQ(intToRoman(num), "MCMXCIV");
    }
    return 0;
}