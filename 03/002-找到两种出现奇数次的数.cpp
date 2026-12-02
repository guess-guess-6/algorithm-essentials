class Solution {
public:
    vector<int> singleNumber(vector<int>& nums) {
        int eor1=0;
        for(int x:nums){
            eor1^=x;
        }
        unsigned int rightOne=(unsigned int)eor1 & (-(unsigned int)eor1);
        int a=0;
        for(int x:nums){
            if(((unsigned int)x&rightOne)==0) a^=x;  //这里判断是否为0的整个式子外侧要加括号，不然会出错 ，因为==的运算符优先级高于& 
        }
        return {a,a^eor1};
    }
};
