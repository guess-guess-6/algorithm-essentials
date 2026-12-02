#include<bits/stdc++.h>
using namespace std;

class stack_to_queue{
	private:
		stack<int> in;
		stack<int> out;
	public:
		stack_to_queue(){
			
		}
		
		void in_to_out(){
			if(out.empty()){
				while(!in.empty()){
					out.push(in.top());
					in.pop();
				}
			}
		}
		
		void push(int value){
			in.push(value);
			in_to_out();
		}
		
		void pop(){
			in_to_out();
			out.pop();
		}
		
		int front(){
			in_to_out();
			return out.top();
		}
		
		bool is_empty(){
			return in.empty()&&out.empty();
		}
		
};

int main(){
	cout << "===== 双栈实现队列 完整测试 =====" << endl;
	stack_to_queue q;

	// 空队列校验
	cout << "\n1. 初始空队列状态：" << (q.is_empty()?"空":"非空") << endl;

	// 连续入队
	cout << "\n2. 连续入队10、20、30：" << endl;
	q.push(10);
	q.push(20);
	q.push(30);
	cout << "当前队头元素：" << q.front() << endl; // 预期10

	// 出队操作
	cout << "\n3. 第一次出队：" << endl;
	q.pop();
	cout << "出队后队头元素：" << q.front() << endl; // 预期20

	// 边入队边出队，验证倒栈逻辑
	cout << "\n4. 入队40、50，再连续出队：" << endl;
	q.push(40);
	q.push(50);
	while(!q.is_empty()){
		cout << "当前出队元素：" << q.front() << endl;
		q.pop();
	}
	cout << "队列清空后状态：" << (q.is_empty()?"空":"非空") << endl;

	cout << "\n===== 所有测试用例执行完成 =====" << endl;
	return 0;
} 
