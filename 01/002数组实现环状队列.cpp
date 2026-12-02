#include<bits/stdc++.h>
using namespace std;
class CircleQueue{
private:
	static const int LIMIT=5;  //同时在队列里的数字个数不要超过LIMIT，同样根据题意自行改变。 
	int queue[LIMIT];
	int r,l,size;

public:
CircleQueue(){
	l=0;
	r=0;
	size=0;
}

bool is_full(){
	return size==LIMIT;
}

bool is_empty(){
	return size==0;
}

bool enQueue(int value){
	if(is_full()){
		return false;
	}
	else{
		queue[r]=value;
		r=r==LIMIT-1?0:(r+1); //实现循环，走到数组尾部，已知队列还不满，直接到0位置。 
		size++;
		return true;
	}
}

bool deQueue(){
	if(is_empty()){
		return false;
	}
	else{
		l=l==LIMIT-1?0:(l+1); //类似右边界，因为是删除元素，不用对数组有什么操作，如果后面还会用到这个位置数据会直接覆盖
		size--;
		return true; 
	}
}

int front(){
	if(is_empty()){
		return -1;
	}
	else{
		return queue[l];
	}
}

int rear(){
	if(is_empty()){
		return -1;
	}
	else{
		int last=r==0?(LIMIT-1):(r-1);  //因为r是最新存入元素的下一个位置
		return queue[last]; 
	}
}

void printQueue(){
	if(is_empty()){
		cout<<"队列为空！"<<endl;
		}
	else{
		int cur=l;
		for(int i=0;i<size;i++){
			cout<<queue[cur]<<" ";
			cur=cur==LIMIT-1?0:cur+1;
		}
		cout<<endl;
	}
}

};

int main(){
	cout << "===== 循环队列完整测试开始 =====" << endl;
	CircleQueue q;

	// 测试1：空队列状态校验
	cout << "\n1. 初始空队列测试：" << endl;
	cout << "空队列front返回值：" << q.front() << endl; // 预期返回-1
	cout << "空队列rear返回值：" << q.rear() << endl;   // 预期返回-1
	cout << "空队列出队返回值：" << (q.deQueue()?"成功":"失败") << endl; // 预期返回失败
	q.printQueue();

	// 测试2：连续入队，填充满队列
	cout << "\n2. 连续入队测试：" << endl;
	for(int i=1;i<=4;i++){
		cout << "入队元素" << i*10 << "，结果：" << (q.enQueue(i*10)?"成功":"失败") << endl;
	}
	q.printQueue(); // 队列元素10 20 30 40，size=4
	cout << "当前队头：" << q.front() << endl; // 预期10
	cout << "当前队尾：" << q.rear() << endl;  // 预期40

	// 测试3：出队操作
	cout << "\n3. 出队测试：" << endl;
	cout << "第一次出队：" << (q.deQueue()?"成功":"失败") << endl; // 出队10
	cout << "第二次出队：" << (q.deQueue()?"成功":"失败") << endl; // 出队20
	q.printQueue(); // 队列元素30 40，size=2
	cout << "出队后队头：" << q.front() << endl; // 预期30
	cout << "出队后队尾：" << q.rear() << endl;  // 预期40

	// 测试4：测试环形绕回效果
	cout << "\n4. 环形绕回测试：" << endl;
	// 此时l=2，r=4，继续入队元素50、60，r会走到数组末尾后跳转到0位置
	cout << "入队元素50：" << (q.enQueue(50)?"成功":"失败") << endl;
	cout << "入队元素60：" << (q.enQueue(60)?"成功":"失败") << endl;
	q.printQueue(); // 队列元素30 40 50 60，size=4
	cout << "绕回后队头：" << q.front() << endl; // 预期30
	cout << "绕回后队尾：" << q.rear() << endl;  // 预期60

	// 测试5：队列满状态测试
	cout << "\n5. 队列满测试：" << endl;
	// 循环队列容量5，当前size=4，再入队一个元素填满
	cout << "入队元素70：" << (q.enQueue(70)?"成功":"失败") << endl;
	q.printQueue(); // 队列已满，size=5
	cout << "尝试往已满队列入队80：" << (q.enQueue(80)?"成功":"失败") << endl; // 预期返回失败

	// 测试6：清空队列测试
	cout << "\n6. 清空队列测试：" << endl;
	while(!q.is_empty()){
		q.deQueue();
	}
	q.printQueue(); // 队列回到空状态
	cout << "清空后front返回值：" << q.front() << endl; // 预期-1

	cout << "\n===== 所有测试用例执行完成 =====" << endl;
	return 0;
} 
