#include<bits/stdc++.h>
using namespace std;
class Bitset{
	private:
		vector<uint32_t> set1;
	public:
		Bitset(int n){ //初始化大小，全刷成0 
			set1.resize((n+31)/32,0);
			//v.resize(n,value) -> 把v变成n大小，如果变小直接从后面删去，变大在后面补，值填入value，可用于初始化。 
			//set的0位存0~31，1位存32~63，...... 
			//一共要存n个数，需要的大小就是 n/32 向上取整 
		}
		
		void add(int num){
			set1[(num/32)]|=(uint32_t)1<<(num%32); 
			//num/32 是找num在set中的位置，num%32是找num在该整数从低到高第几位（从0开始） 
		} 
		
		void remove(int num){
			set1[(num/32)]&=~((uint32_t)1<<(num%32));
			//如果原来是1，就变成0，1左移后取反，就只有要更改的哪一位对应的是0，再和1按位与，其他位会被保留，要更改的那一位变1。 
		} 
		
		void reverse(int num){ //0变1，1变0 
			set1[(num/32)]^=(uint32_t)1<<(num%32);
			//该位和1异或，原来是0会变1，原来是1会变0，任何数和0异或都是它本身 
		} 
		
		bool contain(int num){ //判断num是否存在 
			return  ((set1[(num/32)]>>(num%32))&1)==1;
		}
};

//返回[l,r]区间内的随机整数 
int randInt(int l,int r){
	static mt19937 gen(random_device{}());
	uniform_int_distribution<int> dist(l,r);
	return dist(gen);
} 

//返回[0，1)之间的随机小数
double randDouble(){
	static mt19937 gen(random_device{}());
	uniform_real_distribution<double> dist(0.0,1.0);
	return dist(gen);
} 

int main(){
	int n=1000;
	int testTime=10000;
	cout<<"测试开始"<<endl;
	Bitset set1(n);
	unordered_set<int> hashSet;
	cout<<"调用阶段开始"<<endl;
	double decide=randDouble();
	int number=randInt(0,n-1);
	for(int i=0;i<testTime;i++){
		if(decide<0.333){
			set1.add(number);
			hashSet.insert(number);
		}
		else if(decide<0.666){
			set1.remove(number);
			hashSet.erase(number);
		}
		else{
			set1.reverse(number);
			if(hashSet.count(number)){
				hashSet.erase(number);
			}
			else{
			hashSet.insert(number);
			}
	}}
	cout<<"调用阶段结束"<<endl;
	cout<<"验证阶段开始"<<endl;
	for(int i=0;i<n;i++){
		if(set1.contain(i)!=(hashSet.count(i)>0)){
			cout<<"出错了！"<<endl; 
	}
	} 
cout<<"验证阶段结束"<<endl;
cout<<"测试结束"<<endl;
return 0; 
}


 
