#include<bits/stdc++.h>
using namespace std;

//把0变1，1变0
int flip(int n){
	return n^1;
} 

//用于返回给定数的正负，非负返回1，负数返回0 
int sign(int n){
	return flip((uint32_t)n>>31);
} 

//有溢出风险版： 
int getMax1(int a,int b){
	int c=a-b;
	int returnA=sign(c);  //c如果是正数，证明a更大，returnA为1
	int returnB=flip(returnA);  //a和b只有一个最大值，如果returnA为0，returnB就是1，证明b更大
	return a*returnA+b*returnB; 
}

//无溢出风险版（推荐）：
int getMax2(int a,int b){
	uint32_t c=(uint32_t) a-(uint32_t) b;
	int sa=sign(a); //a的正负1/0
	int sb=sign(b); //b的正负1/0
	int sc=flip(c>>31); //c已被强转为无符号整数，右移31位，高位自动补0，若c原本为负数，最高位为1，flip之后为0，若c原本为正数，最高位为0，flip后为1. 
	int diffAB=sa^sb;  //a,b符号不同时为1
	int sameAB=flip(diffAB);  //a,b符号相同时为1
	int returnA=diffAB*sa+sameAB*sc;  //a,b符号不同并且a为正 或者 a,b符号相同且a更大（即sc为1）
	int returnB=flip(returnA);
	return a*returnA+b*returnB; 
} 

int main(){
	int a;
	int b;
	cin>>a>>b;
	int max_num=getMax2(a,b);
	cout<<max_num<<endl;
	return 0;
} 
