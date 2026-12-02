#include<bits/stdc++.h>
using namespace std;

const int MAXN=100001;
int arr[MAXN];
int help[MAXN];
int n;

void merge(int l,int m,int r){
	int i=l;
	int a=l;
	int b=m+1;
	while(a<=m&&b<=r){
		help[i++]=arr[a]<arr[b]?arr[a++]:arr[b++];
	}
	while(a<=m){
		help[i++]=arr[a++];
	}
	while(b<=r){
		help[i++]=arr[b++];
	}
	for(int j=l;j<=r;j++){
		arr[j]=help[j];
	}
}

void mergeSort(){
	for(int l,r,step=1;step<n;step<<=1){
		l=0;
		while(l<n){
			int m=l+step-1;
			if(m+1>=n) break; //只有左侧有数，右侧没有，无法进行merge，直接跳出，扩大step进入下一轮
			r=min(l+(step<<1)-1,n-1);   //防止r越界 
			merge(l,m,r);
			l=r+1; 
		}
	}
	
}

int main(){
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>arr[i];
	}
	mergeSort();
	for(int i=0;i<n;i++){
		cout<<arr[i]<<" ";
	}
	return 0;
}
