#include<bits/stdc++.h>
using namespace std;

int singleNumber(vector<int> nums){
	int ans=0;
	for(int i=0;i<nums.size();i++){
		ans^=nums[i];
	}
	return ans;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int n;
	vector<int> nums(n);
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>nums[i];
	}
	int ans=singleNumber(nums);
	cout<<ans<<endl;
	return 0;
}
