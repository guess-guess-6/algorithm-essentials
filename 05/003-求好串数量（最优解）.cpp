#include<iostream>
using namespace std;

const int MOD=1000000007;

int num2(int i){
	if(i==1) return 0;
	if(i==2) return 3;
	if(i==3) return 18;
	return (int)(6LL*(i+1)%MOD);
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for(int i=1;i<=10;i++){
		cout<<"长度为"<<i<<",答案："<<num2(i)<<"\n"; 
	}
	return 0;
} 
