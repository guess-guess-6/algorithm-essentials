#include <iostream>
using namespace std;

//最优解
int bags2(int orange){
	//先判断是奇数还是偶数，奇数一定无解
	//这个判断方法就是看这个数的二进制最低位是否为1，奇数的一定为1，偶数的一定为0。 
	if((orange&1)!=0) return -1;
	//18以内的我们单独写 
	if(orange<18){
		if(orange==0) return 0;
		if(orange==6||orange==8) return 1;
		if(orange==12||orange==14||orange==16) return 2;
		//不是上边这些情况的偶数返回-1，无答案
		return -1;	
	} 
	//大于18的，奇数已经排除了，从18开始每隔8个数是一个答案，从3开始
	return (orange-18)/8+3; 
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int orange;
    cin>>orange;
    int ans=bags2(orange);
    cout<<ans<<endl;
    return 0;
}

