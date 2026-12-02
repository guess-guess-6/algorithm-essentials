class Solution {
public:  //这道题的m为3 
    int singleNumber(vector<int>& nums) {
        int cnts[32]={0}; //别忘了加“{} ” 
        for(int num:nums){
            for(int i=0;i<32;i++){
                cnts[i]+=((num>>i)&1); //核心 
            }
        }
        int ans=0;
        for(int i=0;i<32;i++){
            if(cnts[i]%3!=0){
                ans|=(1<<i);  //核心 
            }
        }
        return ans;
    }
};
