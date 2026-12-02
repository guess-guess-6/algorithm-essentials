#include<iostream>
#include<string>
using namespace std;

string win2(int n){
	if(n%5==0||n%5==2) return "B"; //注意：n从0开始 
	return "A";
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for(int i=0;i<=50;i++){
		cout<<i<<":"<<win2(i)<<"\n";
	}
	return 0;
} 
