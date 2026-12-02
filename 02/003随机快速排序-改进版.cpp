#include<bits/stdc++.h>
using namespace std;

const int MAXN=100001;
int arr[MAXN];
int n;
int first,last;

mt19937 rng(time(0));
int randint(int l,int r){
	return uniform_int_distribution<int>(l,r)(rng);
}

void swap(int a,int b){
	int temp=arr[a];
	arr[a]=arr[b];
	arr[b]=temp;
}

void partition(int l,int r,int x){
	first=l;
	last=r;
	int i=l;
	while(i<=last){
		if(arr[i]==x){
			i++;
		}
		else if(arr[i]<x){  //把小于x的数都放到first左边 
			swap(i++,first++);
		}
		else{
			swap(i,last--);  //此处i不++，因为刚刚从last换到i处的数字还没有判断大小 
		}  //把大于x的数都放到last右边 
	}
}  //first到last位置上的数都是==x的 

void quickSort(int l,int r){
	if(l>=r) return;
	int x=arr[l+randint(0,r-l)];
	partition(l,r,x);
	int left=first;
	int right=last;
	quickSort(l,left-1);
	quickSort(right+1,r);
}



int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>arr[i];
	} 
	quickSort(0,n-1);
	for(int i=0;i<n;i++){
		cout<<arr[i]<<" ";
	}
	return 0;
}
