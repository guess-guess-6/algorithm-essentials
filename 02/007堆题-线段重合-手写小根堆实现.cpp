#include<bits/stdc++.h>
using namespace std;

const int MAXN=10001;
struct line{
	int l;
	int r;
}lines[MAXN];
int heap[MAXN];
int n;
int size1;

void swap(int a,int b){
	int temp=heap[a];
	heap[a]=heap[b];
	heap[b]=temp;
}

void heapInsert(int i){
	while(heap[i]<heap[(i-1)/2]){
		swap(i,(i-1)/2);
		i=(i-1)/2;
	}
}

void my_push(int x){
	heap[size1]=x;
	heapInsert(size1);
	size1++;
}

void heapify(int i){
	int l=i*2+1;
	while(l<size1){
		int best=l+1<size1&&heap[l+1]<heap[l]?l+1:l;
		best=heap[i]<heap[best]?i:best;
		if(best==i) return;
		swap(i,best);
		i=best;
		l=i*2+1;
	}
}

void my_pop(){
	swap(0,--size1);
	heapify(0);
}

int my_top(){
	return heap[0];
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	size1=n;
	for(int i=0;i<n;i++){
		cin>>lines[i].l>>lines[i].r;
	}
	sort(lines,lines+n,[](const line& a,const line& b)->bool{
		return a.l<b.l;
	});
	int left=0;
	int right=0;
	int maxc=0;
	for(int i=0;i<n;i++){
		while(size1>0&&my_top()<=lines[i].l){
			my_pop();
		}
		my_push(lines[i].r);
		if(size1>maxc) maxc=size1;
	}
	cout<<maxc<<endl;
	return 0;
} 
