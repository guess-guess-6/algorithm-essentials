mt19937 rng(time(0));
int randint(int l,int r){
	return uniform_int_distribution<int>(l,r)(rng);
}
class Solution {
public:
	int first;
	int last;
	
    int findKthLargest(vector<int>& nums, int k) {
        return randomizedSelect(nums,nums.size()-k);
    }
    
    int randomizedSelect(vector<int>& nums,int i){  //i就是我们要找到位置 
    	int ans=0;
		for(int l=0,r=nums.size()-1;l<=r;){
			partition(nums,l,r,nums[l+randint(0,r-l)]);
			//partition之后，first~last位置的数都是确定下来排好序了的，接下来就看我们要找的位置和first，last位置的相对关系 
			if(i<first){  //i在first左侧，r往左缩 
				r=first-1;
			}
			else if(i>last){  //i在last右侧，l往右缩 
				l=last+1;
			}
			else{  //i在last之间，因为first~last位置的数都是相等的，要找到i位置的数就得到了 
				ans=nums[first];
				break;
			}
		} 
		return ans;
	}
	
	void partition(vector<int>& nums,int l,int r,int x){
		first=l;
		last=r;
		int i=l;
		while(i<=last){
			if(nums[i]==x){
				i++;
			}
			else if(nums[i]<x){
				swap(nums,first++,i++);
			}
			else{
				swap(nums,last--,i);  //注意，这个分支里的i不要移动 
			}
		}
	}
	
	void swap(vector<int>& nums,int a,int b){
		int temp;
		temp=nums[a];
		nums[a]=nums[b];
		nums[b]=temp;
	}
};
