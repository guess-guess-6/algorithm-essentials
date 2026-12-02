class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> ans;
        f(nums,0,ans);
        return ans;
    }

    void f(vector<int>& nums,int i,vector<vector<int>>& ans){
        if(i==(int)nums.size()){
            ans.push_back(nums);
        }
        else{
            for(int j=i;j<(int)nums.size();j++){
                swap(nums[i],nums[j]);  //直接用c++内置的swap函数
                f(nums,i+1,ans);
                swap(nums[i],nums[j]);  //一定得换回来
            }
        }
    }
};
