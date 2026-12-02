#include<iostream>
#include<string>
using namespace std;

//rest->当前还剩多少草，cur->当前轮到哪只牛吃草 
//f会返回在还剩rest草，轮到cur牛的情况下，最后谁赢 
string f(int rest,string cur){
	//cur的队手 
	string enemy=(cur=="A")?"B":"A";
	//看0-4的情况
	if(rest<5){
		return (rest==0)||(rest==2)?enemy:cur;
	} 
	int pick=1; //记录cur当前轮吃多少
	//每个小于当前rest的4的幂都试一次，递归，如果结果是cur胜利就返回
	//如果都试遍了还是找不到cur能赢的方案，就肯定是enemy赢 
	while(pick<=rest){
		if(f(rest-pick,enemy)==cur) return cur;
		pick*=4;
	} 
	return enemy; 
}

string win1(int n){
	return f(n,"A");
}

//打印结果 
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for(int i=0;i<=50;i++){
		cout<<i<<":"<<win1(i)<<"\n";
	}
	return 0;
} 
