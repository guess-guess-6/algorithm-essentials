#include<iostream>
#include<climits>
#include<algorithm>
using namespace std;

int f(int rest){
	if(rest<0) return INT_MAX;
	if(rest==0) return 0;
	//使用一个装8个橘子的袋子后剩下的橘子还能装几个袋子 
	int p1=f(rest-8);
	//使用一个装6个橘子的袋子后剩下的橘子还能装几个袋子 
	int p2=f(rest-6); 
	//如果f(rest-8)返回的是INT_MAX说明先使用一个装8橘子袋子行不通，加个0不改变它原本返回的值，不能加INT_MAX，会溢出 
	//如果行得通，p1此时是f返回的值，再加上之前那一个装8个橘子的袋子 
	p1+=p1==INT_MAX?0:1;
	//先用一个装6个橘子的袋子同理 
	p2+=p2==INT_MAX?0:1;
	return min(p1,p2); //最后要返回装的袋子数更少的方案 
}

int bags1(int orange){
	int ans=f(orange);
	return ans==INT_MAX?-1:ans;
} 

//打印0-100内的答案，找规律 
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for(int orange=0;orange<100;orange++){
		cout<<orange<<":"<<bags1(orange)<<"\n";
	}
	return 0;
} 

