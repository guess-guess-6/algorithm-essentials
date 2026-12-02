#include<iostream>
using namespace std;

bool is1(int num){
	for(int start=1,sum;start<=num;start++){
		sum=start;
		for(int j=start+1;j<=num;j++){
			if(sum+j>num){
				break;
			}
			if(sum+j==num) return true;
			sum+=j;
		}
	}
	return false;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for(int num=1;num<200;num++){
		cout<<num<<":"<<(is1(num)?"T":"F")<<"\n";
	}
	return 0;
} 
