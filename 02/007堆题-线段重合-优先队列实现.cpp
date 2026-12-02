#include<bits/stdc++.h>
using namespace std;

const int MAXN=10001;
struct line{  //自定义一个结构体存线段，更直观，也更好自定义比较器 
	int l;
	int r;
}lines[MAXN];
int n;

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	//小根堆 
	auto cmp=[](const int a,const int b)->bool{
		return a>b;
	};
	priority_queue<int,vector<int>,decltype(cmp)> heap(cmp);
	for(int i=0;i<n;i++){
		cin>>lines[i].l>>lines[i].r; 
	}
	//自定义一个比较器，将线段按开始位置从小到大排序
	sort(lines,lines+n,[](const line& a,const line& b)->bool{
		return a.l<b.l;  
	});
	int cnt=0;
	int maxc=0;
	for(int i=0;i<n;i++){
		int left=lines[i].l;
		int right=lines[i].r;
		while(!heap.empty()&&heap.top()<=left){
			heap.pop();
		}
		heap.push(right);
		cnt=heap.size();
		if(cnt>maxc) maxc=cnt;
	}
	cout<<maxc<<endl; 
	return 0;
}
