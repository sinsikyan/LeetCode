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
    ASSERT_EQ(intToRoman(3), "III");
    ASSERT_EQ(intToRoman(4), "IV");
    ASSERT_EQ(intToRoman(9), "IX");
    ASSERT_EQ(intToRoman(58), "LVIII");
    ASSERT_EQ(intToRoman(1994), "MCMXCIV");
}