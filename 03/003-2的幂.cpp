class Solution {
public:
    bool isPowerOfTwo(int n) {
        return n>0&&n==(n&-n); //2的幂肯定不是负数
        //-n也可以用(~n+1)代替
    }
};
