#include<bits/stdc++.h>
using namespace std;

class queue_to_stack{
	private:
		queue<int> q;
	public:
		queue_to_stack(){
		}
		
		void push(int value){
			int n=q.size();
			q.push(value);
			for(int i=0;i<n;i++){
				int x=q.front();
				q.pop(); 
				q.push(x);
			}
		}
		
		void pop(){
			q.pop();
		}
		
		int top(){
			return q.front();
		}
		
		bool empty(){
			return q.empty();
		}
		
		void print_stack(){
			queue<int> temp = q;
			cout << "当前栈（栈顶→栈底）：";
			while(!temp.empty()){
				cout << temp.front() << " ";
				temp.pop();
			}
			cout << endl;
		}
		
};

int main(){
	cout << "===== 单队列实现栈 完整测试 =====" << endl;
	queue_to_stack st;

	// 测试1：空栈校验
	cout << "\n1. 初始空栈状态：" << (st.empty()?"空":"非空") << endl;

	// 测试2：连续入栈
	cout << "\n2. 连续入栈10、20、30：" << endl;
	st.push(10);
	st.push(20);
	st.push(30);
	st.print_stack();
	cout << "当前栈顶元素：" << st.top() << endl; // 预期30

	// 测试3：出栈操作
	cout << "\n3. 第一次出栈：" << endl;
	st.pop();
	st.print_stack();
	cout << "出栈后栈顶元素：" << st.top() << endl; // 预期20

	// 测试4：边入边出验证逻辑
	cout << "\n4. 入栈40、50，再连续出栈：" << endl;
	st.push(40);
	st.push(50);
	st.print_stack();
	while(!st.empty()){
		cout << "当前出栈元素：" << st.top() << endl;
		st.pop();
	}
	cout << "清空后栈状态：" << (st.empty()?"空":"非空") << endl;

	cout << "\n===== 所有测试用例执行完成 =====" << endl;
	return 0;
} 
