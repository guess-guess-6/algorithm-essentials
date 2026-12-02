#include<bits/stdc++.h>
using namespace std;

struct QueueNode{
	int data;
	QueueNode* next;
	QueueNode(int val):data(val),next(nullptr){}//链表节点结构体 的构造函数 初始化列表写法
    //作用： 在创建QueueNode对象时，直接把传入的val赋值给data成员，同时把next指针初始化为空，避免出现未初始化的野指针。
};

class LinkedQueue{
	private:
		QueueNode* front;
		QueueNode* rear;
		int size;
	
	public:
	LinkedQueue(){   //构造函数，用于初始化空队列 
		front=nullptr;
		rear=nullptr;
		size=0;
	}	
	
	bool is_empty(){
		if(size==0) return true;
		return false;
	}
	
	void push(int val){
		QueueNode* newNode=new QueueNode(val);
		if(is_empty()){
			front=newNode;
			rear=newNode;
		}
		else{
			rear->next=newNode;
			rear=rear->next;
		}
		size++;
	} 
	
	void pop(){
		if(is_empty()){
			cout<<"队列为空，无法出队！"<<endl;
			return;
		}
		QueueNode* temp=front;
		front=front->next;
		delete temp;
		size--;
		if(front==nullptr){  //如果删除的是最后一个节点，那删前front->next是指向空的，front=front->next后front就变空了 
			rear=nullptr;   //删后front指向空了，可rear仍指向被删掉的节点，这块内存已经变成了被系统回收的无效内存，rear变成了野指针，不能这样所以把他手动指向nullptr 
		}
	}
	
	int getFront(){
		if(is_empty()){
			cout<<"队列为空"<<endl;
			return -1;
		}
		return front->data;
	} 
	
	int getBack(){
		if(is_empty()){
			cout<<"队列为空"<<endl;
			return -1; 
		}
		return rear->data;
	}
	
	int getSize(){
		return size;
	}
	
	void display(){
		QueueNode* p=front;
		cout<<"队列所有元素（队头到队尾）："<<endl;
		while(p!=nullptr){
			cout<<p->data<<" ";
			p=p->next;
		} 
		cout<<endl;
	}
	
	~LinkedQueue(){   //析构函数，释放所有节点内存，防止内存泄露。 
		while(!is_empty()){
			pop();
		}
	}
	
};

int main(){
	LinkedQueue q;
	q.push(10);
	q.push(20);
	q.push(30);
	q.display();  
    cout << "队头元素：" << q.getFront() << endl;  
    cout << "队尾元素：" << q.getBack() << endl;   
    cout << "队列大小：" << q.getSize() << endl; 
	
	q.pop();
	q.display();
	cout<<q.getFront()<<endl; 
    
    q.pop();
    q.pop();
    cout<<"队列是否为空：" << (q.is_empty() ? "是" : "否") << endl;
    q.pop();
    return 0;
} 
