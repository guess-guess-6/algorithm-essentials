#include<bits/stdc++.h>
using namespace std;

//返回栈底元素的值，并把栈底元素移除，栈内其他元素仍组成一个栈 
int bottomOut(stack<int>& s){
	int ans=s.top();
	s.pop();
	if(s.empty()){ //只剩最后一个元素在栈里时调用bottomOut函数栈就是空了，所以最后一个元素被弹出却没有机会被重新压入，这样就实现了栈底元素被移除的效果 
		return ans;
	}
	int last=bottomOut(s); //最后一个元素的值是被当作每一层递归的last一层一层返上去，最终返回的。 
	s.push(ans);
	return last;
}

void reverse(stack<int>& s){
	if(s.empty()) return;
	int num=bottomOut(s); //把当前栈底元素取出来
	reverse(s); //把去除了栈底元素的栈倒过来
	s.push(num); //再把栈底元素压到栈顶 
}  

//正确输出就是 1 2 3 4 5 哦，不要搞反了，注意栈的特点 
int main(){
	stack<int> s;
	for(int i=1;i<=5;i++){
		s.push(i);
	}
	reverse(s);
	while(!s.empty()){
		cout<<s.top()<<" ";
		s.pop();
	}
	return 0;
}
