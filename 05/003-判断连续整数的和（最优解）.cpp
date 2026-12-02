#include<iostream>
using namespace std;

bool is2(int num){
	return (num&(num-1))!=0;
}
//这是判断某数是否为2的幂的位运算写法
//2的幂的二进制只有一位是1，减1之后除了最高位剩下的位全为1，按位与的结果必为0
//如果结果不是0，那么就不是2的幂。 

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for(int num=1;num<200;num++){
		cout<<num<<":"<<(is2(num)?"T":"F")<<"\n";
	}
	return 0;
} 
