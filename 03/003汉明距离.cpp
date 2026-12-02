class Solution {
public:
    int hammingDistance(int x, int y) {
        return getOneNumber(x^y);
    }
    int getOneNumber(int n){
        //这题即使是输入的是负数，也不用做无符号右移处理，因为右移之后最高位补出来的数不会用到。
        n=(n & 0x55555555)+((n>>1) & 0x55555555); //5 ->0101
        n=(n & 0x33333333)+((n>>2) & 0x33333333); //3 ->0011
        n=(n & 0x0f0f0f0f)+((n>>4) & 0x0f0f0f0f); //0f ->0000 1111
        n=(n & 0x00ff00ff)+((n>>8) & 0x00ff00ff); //00ff ->00000000 11111111
        n=(n & 0x0000ffff)+((n>>16) & 0x0000ffff);
        //0000 ffff ->00000000 00000000 11111111 11111111
        return n;
    }
};
