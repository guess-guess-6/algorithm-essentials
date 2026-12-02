#include<bits/stdc++.h>
using namespace std;
//支持 push ，pop ，top 操作，并能在常数时间内检索到最小元素的栈。
class minStack{
	private:
		stack<int> min;
		stack<int> data;
	public:
		minStack(){
		}
		
		void push(int value){
			data.push(value);
			if(min.empty()||value<min.top()){
				min.push(value);
			}
			else{
				min.push(min.top());
			}
		}
		
		void pop(){
			data.pop();
			min.pop();
		}
		
		int top(){
			return data.top();
		}
		
		int getMin(){
			return min.top(); 
		}
		
		void print_status(){
			cout << "当前栈顶：" << top() << " | 当前最小值：" << getMin() << endl;
		}
};

int main(){
	cout << "===== 常数时间最小栈 完整测试 =====" << endl;
	minStack st;

	// 测试1：连续入栈不同数值，验证最小值同步更新
	cout << "\n1. 依次入栈 3、2、5、1、4：" << endl;
	st.push(3); st.print_status(); // 栈顶3，最小值3
	st.push(2); st.print_status(); // 栈顶2，最小值2
	st.push(5); st.print_status(); // 栈顶5，最小值2
	st.push(1); st.print_status(); // 栈顶1，最小值1
	st.push(4); st.print_status(); // 栈顶4，最小值1

	// 测试2：连续出栈，验证最小值随元素弹出同步回退
	cout << "\n2. 连续出栈：" << endl;
	st.pop(); st.print_status(); // 弹出4，栈顶1，最小值1
	st.pop(); st.print_status(); // 弹出1，栈顶5，最小值2
	st.pop(); st.print_status(); // 弹出5，栈顶2，最小值2
	st.pop(); st.print_status(); // 弹出2，栈顶3，最小值3

	cout << "\n===== 所有测试用例执行完成 =====" << endl;
	return 0;
} 
