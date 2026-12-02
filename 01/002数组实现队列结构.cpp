#include<bits/stdc++.h>
using namespace std;

class Queue{  //常数时间更好，但要明确加入操作的总次数(一定注意是加入操作的总次数)，更常用 
	private:
		static const int LIMIT=100;//该常量值根据题目描述变化
		//加上static就说明这个常量属于整个类，而不是该类的某个对象，那么只要不改LIMIT创建出来的Queue就都是这个大小
		int queue[LIMIT];
		int l,r;
	public:
		Queue(){ //不需要写queue，因为C++在创建Queue对象时 ，会自动给这个固定数组在栈上分配完整的LIMIT大小的连续内存，构造函数执行前数组的空间就已经全部准备就绪了 
		//写了queue反而会报错，因为数组名在C++中是指向数组首元素的常量指针，常量指针是不能被直接赋值的
		l=0;
		r=0;	
		} //构造函数
			
		bool is_full(){
			return r-l==LIMIT;
		}
			
		bool is_empty(){
			return l==r;
		}
		
		bool push(int value){
			if(is_full()) return false;
			else{
				queue[r++]=value;
				return true;
				}		
		} 
		
		int pop(){
			if(is_empty()) return -1;
			return queue[l++];
		}
		
		int get_head(){
			if(is_empty()) return -1; 
			return queue[l];
		}
		
		int get_tail(){
			return queue[r-1];
		}
			
		int size(){
			return r-l;
		}
			
		
};

int main(){
	Queue q;
	cout << "=== 1. 初始状态测试 ===" << endl;
    cout << "队列是否为空: " << (q.is_empty() ? "是" : "否") << endl; // 应输出: 是
    cout << "当前大小: " << q.size() << endl;                         // 应输出: 0

    cout << "\n=== 2. 入队测试 ===" << endl;
    for (int i = 1; i <= 5; i++) {
        q.push(i * 10);
        cout << "入队 " << i * 10 << ", 当前大小: " << q.size() 
             << ", 队头: " << q.get_head() << ", 队尾: " << q.get_tail() << endl;
    }
    // 预期: 大小5, 队头10, 队尾50

    cout << "\n=== 3. 出队测试 ===" << endl;
    cout << "弹出元素: " << q.pop() << endl; // 应弹出 10
    cout << "弹出后队头: " << q.get_head() << endl; // 应变为 20
    cout << "当前大小: " << q.size() << endl;       // 应为 4

    cout << "\n=== 4. 边界测试 (空队列) ===" << endl;
    // 连续弹出直到为空
    while (!q.is_empty()) {
        q.pop();
    }
    cout << "清空后是否为空: " << (q.is_empty() ? "是" : "否") << endl; // 应输出: 是
    cout << "尝试从空队列获取队头: " << q.get_head() << endl;          // 应输出: -1 (保护值)

    cout << "\n=== 5. 假溢出重置测试 ===" << endl;
    // 之前弹出了5个元素，l和r都增加了。现在重新入队，验证指针是否还能正常工作
    q.push(99);
    q.push(88);
    cout << "重置后入队两个元素，队头: " << q.get_head() << ", 队尾: " << q.get_tail() << endl;
    // 预期: 队头99
    // 如果要彻底避免假溢出，建议在 is_empty 为真时手动重置 l=r=0，或者使用循环队列。

    cout << "\n=== 6. 满队列测试 ===" << endl;
    Queue q2;
    // 填满队列
    for (int i = 0; i < 100; i++) {
        q2.push(i);
    }
    cout << "队列是否已满: " << (q2.is_full() ? "是" : "否") << endl; // 应输出: 是
    cout << "尝试向满队列入队: " << (q2.push(999) ? "成功" : "失败") << endl; // 应输出: 失败

	return 0;
}
 
