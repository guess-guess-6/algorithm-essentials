#include<bits/stdc++.h>
using namespace std;

class stack1{
	private:
		static const int LIMIT=100;  //同时在栈里的元素不能超过LIMIT个 
		int stack[LIMIT];
		int size;
	public:
		stack1(){
			size=0;
		}
		
		bool is_empty(){
			return size==0;
		}
		
		bool is_full(){
			return size==LIMIT;
		}
		
		bool push(int value){
			if(is_full()){
				return false;
			}else{
				stack[size++]=value;
				return true;
			}
		}
		
		bool pop(){
			if(is_empty()) return false;
			else{
				size--;
				return true;
			}
		}
		
		int top(){
			if(is_empty()) return -1;
			else{
				return stack[size-1];  //注意，size是栈中最后一个元素的下一个位置 
			}
		}
		
		int count(){
			return size;
		} 
		void print_stack(){
			cout << "当前栈（栈底→栈顶）：";
			if(is_empty()){
				cout << "空";
			}else{
				for(int i = 0; i < size; i++){
					cout << stack[i] << " ";
				}
			}
			cout << " | 元素总数：" << count() << " | 满状态：" << (is_full()?"是":"否") << endl;
		}
};

int main(){
	cout << "===== 固定数组栈完整测试开始 =====" << endl;
	stack1 st;

	// 测试1：空栈边界校验
	cout << "\n1. 初始空栈测试：" << endl;
	cout << "空栈取栈顶返回值：" << st.top() << endl;
	cout << "空栈执行出栈操作：" << (st.pop()?"成功":"失败") << endl;
	st.print_stack();

	// 测试2：连续入栈操作
	cout << "\n2. 连续入栈测试：" << endl;
	for(int i = 1; i <= 6; i++){
		int val = i * 10;
		cout << "入栈元素" << val << "，结果：" << (st.push(val)?"成功":"失败") << endl;
	}
	st.print_stack();
	cout << "当前栈顶元素：" << st.top() << endl;

	// 测试3：连续出栈操作
	cout << "\n3. 连续出栈测试：" << endl;
	cout << "第一次出栈：" << (st.pop()?"成功":"失败") << endl;
	cout << "第二次出栈：" << (st.pop()?"成功":"失败") << endl;
	st.print_stack();
	cout << "出栈后栈顶元素：" << st.top() << endl;

	// 测试4：栈满边界测试
	cout << "\n4. 栈满场景测试：" << endl;
	// 快速填充剩余空位，把栈填到LIMIT=100的上限
	for(int i = 1; i <= 96; i++){
		st.push(i);
	}
	cout << "填满栈后尝试额外入栈元素999：" << (st.push(999)?"成功":"失败") << endl;
	st.print_stack();

	// 测试5：清空栈测试
	cout << "\n5. 清空栈测试：" << endl;
	while(!st.is_empty()){
		st.pop();
	}
	st.print_stack();
	cout << "清空后取栈顶返回值：" << st.top() << endl;

	cout << "\n===== 所有测试用例执行完成 =====" << endl;
	return 0;
} 
