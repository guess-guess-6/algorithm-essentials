#include<bits/stdc++.h>
using namespace std;

const int MAXN=100001;
int nums[MAXN];
int help[MAXN];
int n;

void merge(int l,int m,int r){
	int i=l;
	int a=l;
	int b=m+1;
	while(a<=m&&b<=r){
		help[i++]=nums[a]<nums[b]?nums[a++]:nums[b++];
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
}

void mergeSort(int l,int r){
	if(l==r) return;
	int m=l+(r-l)/2;
	mergeSort(l,m);
	mergeSort(m+1,r);
	merge(l,m,r); 
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>nums[i];
	}
	mergeSort(0,n-1);
	for(int i=0;i<n;i++){
		cout<<nums[i]<<" ";
	}
	return 0;
}
