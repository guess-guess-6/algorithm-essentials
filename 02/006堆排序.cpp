#include<bits/stdc++.h>
using namespace std;

const int MAXN=100001;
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
	int l=i*2+1;
	while(l<size){
		int best=l+1<size&&arr[l+1]>arr[l]?l+1:l;
		best=arr[i]>arr[best]?i:best;
		if(best==i) break;
		swap(i,best);
		i=best;
		l=i*2+1;
	}
}

void heapSort1(){ //从顶到底 
	for(int i=0;i<n;i++){
		heapInsert(i);
	}
	int size=n;
	while(size>1){
		swap(0,--size);
		heapify(0,size);
	}
}

void heapSort2(){
	for(int i=n-1;i>=0;i--){
		heapify(i,n);
	}
	int size=n;
	while(size>1){
		swap(0,--size);
		heapify(0,size);
	}
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>arr[i];
	}
	heapSort1();
	//heapSort2();
	for(int i=0;i<n;i++){
		cout<<arr[i]<<" ";
	}
	return 0;
} 
