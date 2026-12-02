#include<bits/stdc++.h>
using namespace std;
int find_peak(vector<int> arr){
	int n=arr.size();
	if(n==1) return 0;
	if(arr[n-1]>arr[n-1]) return n-1;
	if(arr[0]>arr[1]) return 0;
	int l=1,r=n-2,m=0;
	int ans=-1;
	while(l<=r){
		m=l+(r-l)/2;
		if(arr[m]<arr[m+1]) l=m+1;
		else if(arr[m]<arr[m-1]) r=m-1;
		else{
			ans=m;
			break;
		}
		return ans;
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int n;
	cin>>n;
	vector<int> arr(n);
	for(int i=0;i<n;i++){
		cin>>arr[i];
	}
	int pos=find_peak(arr);
	cout<<pos;
	return 0;
}
