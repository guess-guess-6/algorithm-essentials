#include<bits/stdc++.h>
using namespace std;

const int MAXN=100;
int arr[MAXN];
int n;

void swap(int a,int b){
	int temp=arr[a];
	arr[a]=arr[b];
	arr[b]=temp;
} 

void heapInsert(int i){
	while(arr[i]>arr[(i-1)/2]){
		swap(i,(i-1)/2);
		i=(i-1)/2;
	}
}

void heapify(int i,int size){
	int l=i*1+1;
	while(l<size){ //左孩子存在 
		//找左右孩子中数更大的位置 
		int best=l+1<size&&arr[l+1]>arr[l]?l+1:l; //要先判断右孩子是否存在
		best=arr[best]>arr[i]?best:i; //找现在的best位置和i位置哪里的数更大
		if(best==1) break; //i位置的数无法往下走
		swap(best,i);
		i=best;
		l=i*2+1; //仍在while循环里，i更新了，自然也要更新l才好判断当前i位置是否还有左孩子 
	}
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	return 0;
}
