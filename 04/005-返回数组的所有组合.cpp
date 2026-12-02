class Solution {
public:
    void f(const vector<int>& nums,int i,vector<int>& path,int size,vector<vector<int>>& ans){
        if(i==(int)nums.size()){
            ans.push_back(vector<int>(path.begin(),path.begin()+size));
        }
        else{
            int j=i+1;
            while(j<(int)nums.size()&&nums[j]==nums[i]){
                j++;
            }
            //j是i后边和i不相等的第一个数的位置
            f(nums,j,path,size,ans);  //当前i位置的数x,要0个
            for(;i<j;i++){
                path[size++]=nums[i]; //x被多加进去一个
                f(nums,j,path,size,ans); //size在上一句已经加1了
            }
        }
    }


    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        vector<vector<int>> ans;
        sort(nums.begin(),nums.end()); //原数组升序排序
        vector<int> path(nums.size());
        f(nums,0,path,0,ans);
        return ans;
    }
};
