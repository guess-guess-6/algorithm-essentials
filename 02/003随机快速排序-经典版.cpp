#include<bits/stdc++.h> 
using namespace std;

mt19937 rng(time(0));
int randint(int l,int r){
    return uniform_int_distribution<int>(l,r)(rng);
}

const int MAXN=100001;
int arr[MAXN];
int n;

void myswap(int a,int b){
	int temp=arr[a];
	arr[a]=arr[b];
	arr[b]=temp;
}

int partition(int l,int r,int x){
	int a=l;  //a指向的是已经确定<=x的所有数的最右侧位置的下一个位置 
	int xi=0;
	for(int i=l;i<=r;i++){
		if(arr[i]<=x){
			myswap(a,i);  //如果i位置的数<=x,把该位置的数和a位置的数交换，然后a++，使得所有<=x的数都被换到l~a-1位置 
			if(arr[a]==x) xi=a;
			a++;
		}
	}
	myswap(xi,a-1);  //把某个位置上==x的数和a-1处的数交换，使得这一块<=x的数最右侧是==x的，确定下来了x的位置 
	return a-1;
}

void quickSort(int l,int r){
	if(l>=r) return;
	int x=arr[l+randint(0,r-l)]; //x是arr中l~r某一位置的数
	int mid=partition(l,r,x);
	quickSort(l,mid-1);
	quickSort(mid+1,r); 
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
