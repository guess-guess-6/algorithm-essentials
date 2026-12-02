class Solution {
public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        vector<vector<int>> ans;
        f(nums,0,ans);
        return ans;
    }

    void f(vector<int>& nums,int i,vector<vector<int>>& ans){
        if(i==(int)nums.size()){
            ans.push_back(nums);
        }
        else{
            unordered_set<int> used;
            for(int j=i;j<(int)nums.size();j++){
                if(!used.contains(nums[j])){ //nums[j]这个数没有在i位置出现过
                    used.insert(nums[j]); //别忘了加进去
                    swap(nums[i],nums[j]);
                    f(nums,i+1,ans);
                    swap(nums[i],nums[j]);
                }
            }
        }
    }
};
