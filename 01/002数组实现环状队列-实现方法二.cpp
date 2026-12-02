#include<bits/stdc++.h>
using namespace std;
class circleQueue{
	private:
		static const int MAXN=100;
		int q[MAXN];
		int l,r;
	public:
		circleQueue(){
			l=0;
			r=0;
		}
		
		bool is_empty(){
			return l==r;
		}
		
		bool is_full(){
			return (r+1)%MAXN==l;
		}

		bool push(int value){
			if(is_full()) return false;
			q[r]=value;
			r=(r+1)%MAXN;
			return true;
		}
		
		bool pop(){
			if(is_empty()) return false;
			l=(l+1)%MAXN;
			return true;
		}
		
		int getfront(){
			if(is_empty()) return -1;
			return q[l];
		}
		
		int getrear(){
			if(is_empty()) return -1;
			return q[(r-1+MAXN)%MAXN];  //防止r在0位置时数组越界。 
		}
		
		int getsize(){
			return (r-l+MAXN)%MAXN;
		} 
};

void test(){
    circleQueue cq;

    // 1. 初始状态：应为空
    cout << "初始状态 is_empty = " << cq.is_empty() << " (期望 1)" << endl;
    cout << "初始状态 getfront = " << cq.getfront() << " (期望 -1)" << endl;
    cout << "初始状态 getrear  = " << cq.getrear()  << " (期望 -1)" << endl;
    cout << "------------------------------" << endl;

    // 2. 依次入队 1 2 3
    for(int i = 1; i <= 3; i++){
        bool ok = cq.push(i);
        cout << "push " << i << " -> " << ok
             << " | front=" << cq.getfront()
             << " rear="  << cq.getrear() << endl;
    }
    cout << "------------------------------" << endl;

    // 3. 出队一个，检查队头变化
    cq.pop();
    cout << "pop 后 front=" << cq.getfront()
         << " (期望 2) rear=" << cq.getrear()
         << " (期望 3)" << endl;
    cout << "------------------------------" << endl;

    // 4. 测试队满：MAXN=100 实际最多存 99 个
    circleQueue full;
    int cnt = 0;
    while(full.push(cnt)) cnt++;
    cout << "最多入队元素个数 = " << cnt << " (期望 99)" << endl;
    cout << "队满时 is_full = " << full.is_full() << " (期望 1)" << endl;
    cout << "队满时 front=" << full.getfront()
         << " (期望 0) rear=" << full.getrear()
         << " (期望 98)" << endl;
    cout << "------------------------------" << endl;

    // 5. 测试循环：出队再入队，验证下标回绕
    for(int i = 0; i < 50; i++) full.pop();     // 出 50 个
    for(int i = 100; i < 150; i++) full.push(i); // 再入 50 个
    cout << "循环后 front=" << full.getfront()
         << " (期望 50) rear=" << full.getrear()
         << " (期望 149)" << endl;
    cout << "------------------------------" << endl;

    // 6. 清空后测试空状态
    while(!full.is_empty()) full.pop();
    cout << "清空后 is_empty = " << full.is_empty() << " (期望 1)" << endl;
    cout << "清空后 getfront = " << full.getfront()
         << " (期望 -1) getrear = " << full.getrear()
         << " (期望 -1)" << endl;
}


int main(){
	test();
	return 0;
} 
