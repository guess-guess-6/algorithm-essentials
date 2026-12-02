#include<bits/stdc++.h>
using namespace std;

//返回栈的深度 
int deep(stack<int>& s){
	if(s.empty()) return 0;
	int num=s.top();
	s.pop();
	int d=deep(s)+1;
	s.push(num); //不要忘了压回去，同时也要在算出d之后才压回去 
	return d; 
}

//返回栈从栈顶开始往下deep层的最大值
int maxOf(stack<int>& s,int deep){
	if(deep==0) return INT_MIN;
	int num=s.top();
	s.pop();
	int restmax=maxOf(s,deep-1);
	int mx1=max(num,restmax);
	s.push(num);
	return mx1;
}

//返回从栈顶往下deep层，max出现了几次
int times(stack<int>& s,int deep,int mx){
	if(deep==0) return 0;
	int num=s.top();
	s.pop();
	int resttime=times(s,deep-1,mx);
	int t=resttime+(num==mx?1:0);
	s.push(num);
	return t;
} 

//把k个max沉到deep层栈的底部
//很妙，画个图，自己模拟一遍就都懂了 
void down(stack<int>& s,int deep,int mx,int k){
	if(deep==0){
		for(int i=0;i<k;i++){
			s.push(mx);
		}
	}
	else{
		int num=s.top();
		s.pop();
		down(s,deep-1,mx,k);
		if(num!=mx){
			s.push(num);
		}
	}
}

void sort(stack<int>& s){
	int d=deep(s);
	while(d>0){
		int mx=maxOf(s,d);
		int k=times(s,d,mx);
		down(s,d,mx,k);
		d-=k;
	}
} 

int main(){
	stack<int> test;
	int init[]={1,5,4,5,3,2,3,1,4,2};
	for(int x:init){
		test.push(x);
	}
	sort(test);
	while(!test.empty()){
		cout<<test.top()<<" ";
		test.pop();
	}
	return 0;
}
