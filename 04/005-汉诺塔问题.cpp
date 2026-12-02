#include<bits/stdc++.h>
using namespace std;

void f(int n,string from,string to,string other){
	if(n==1){
		cout<<"移动圆盘1"<<"从"<<from<<"到"<<to<<endl; 
	}
	else{
		f(n-1,from,other,to);
		cout<<"移动圆盘"<<n<<"从"<<from<<"到"<<to<<endl;
		f(n-1,other,to,from); 
	}
}

void hanoi(int n){
	if(n>0){
		f(n,"左","右","中"); 
	}
}

int main(){
	int n=3;
	hanoi(n);
	return 0;
} 
