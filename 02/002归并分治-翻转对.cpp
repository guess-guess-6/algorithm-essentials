class Solution {
public:
    static const int MAXN=50001;
    int help[MAXN];

    int merge(vector<int>& nums,int l,int m,int r){
        int ans=0;
        for(int i=l,j=m+1;i<=m;i++){
            while(j<=r&&(long long)nums[i]>(long long)nums[j]*2){   //防止nums[j]*2溢出,要先把nums[j]转为long long再乘2
                j++;
            }
            ans+=j-m-1;
        }
        int a=l;
        int b=m+1;
        int i=l;
        while(a<=m&&b<=r){
            help[i++]=nums[a]<=nums[b]?nums[a++]:nums[b++];
        }
        while(a<=m){
            help[i++]=nums[a++];
        }
        while(b<=r){
            help[i++]=nums[b++];
        }
        for(int j=l;j<=r;j++){
            nums[j]=help[j];
        }
        return ans;
    }

    int count(vector<int>& nums,int l,int r){
        if(l==r) return 0;
        int m=l+(r-l)/2;
        return count(nums,l,m)+count(nums,m+1,r)+merge(nums,l,m,r);
    }

    int reversePairs(vector<int>& nums) {
        return count(nums,0,nums.size()-1);
    }
};
