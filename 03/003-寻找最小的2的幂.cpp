#include<bits/stdc++.h>
using namespace std;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	cin>>n;
	if(n<=0){
		cout<<1<<endl;
		return 0;
	}
	n--;
	n|=n>>1;  //因为能走到这里的n肯定是>0的，而且如果不存在>=n的2的幂还要返回最小整数，就不再用无符号右移了 
	n|=n>>2;  //如果要用无符号右移这样写 uint32_t u = static_cast<uint32_t>(n);然后n都改成u 
	n|=n>>4;
	n|=n>>8;
	n|=n>>16;
	cout<<n+1<<endl;//如果n不存在>=n的2的幂（n即为最大整数）会输出最小整数，可以自己输入2147483647试一试 
	return 0;       //但是这个属于非标准保证的行为，别当正经写法，核心不在这就不在此处浪费时间了 
}
