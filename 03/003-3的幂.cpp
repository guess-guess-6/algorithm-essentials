class Solution {
public:
    bool isPowerOfThree(int n) {
        return n>0&&1162261467%n==0; //3的幂一定>0
    }
};
