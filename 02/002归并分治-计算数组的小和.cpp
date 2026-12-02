#include<bits/stdc++.h>
using namespace std;

const int MAXN=100001;
int arr[MAXN];
int help[MAXN];
int n;

long long merge(int l,int m,int r){
	long long ans=0;
	for(int i=l,j=m+1,sum=0;j<=r;j++){  //进循环计算跨左右两边的答案时，左右两边的数组都是有序的，所以i和sum只在开始赋初值 ，后边i和sum都是递增的 
		while(i<=m&&arr[i]<=arr[j]){   //把 i<=m放在前面先判断 ，防止越界访问 
			sum+=arr[i++];
		}
		ans+=sum;
	}
	int a=l;  //计算完跨越左右的答案后，把左右部分排成有序 
	int i=l;
	int b=m+1;
	while(a<=m&&b<=r){
		help[i++]=arr[a]<arr[b]?arr[a++]:arr[b++];  //后面的a和b一定要++ 
	}
	while(a<=m){
		help[i++]=arr[a++];
	}
	while(b<=r){
		help[i++]=arr[b++];
	}
	for(int j=l;j<=r;j++){  //注意拷回去的是l-r不要再错拷成0-n了 
		arr[j]=help[j];
	}
	return ans;
} 

long long smallsum(int l,int r){ //因为要返回的是和，防止溢出用long long 
	if(l==r){
		return 0;
	}
	int m=(l+r)>>1; //右移一位相当于除以2
	return smallsum(l,m)+smallsum(m+1,r)+merge(l,m,r); //左侧答案+右侧答案+跨越左右的答案 
}

int main(){
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>arr[i];
	}
	long long ans=smallsum(0,n-1);
	cout<<ans<<endl; 
	return 0;
}
