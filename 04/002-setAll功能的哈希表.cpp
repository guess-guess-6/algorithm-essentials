#include<iostream>
#include<unordered_map>
#include<cstdio>
using namespace std;

unordered_map<int,pair<int,int>> mp;
int setAllTime=-1;
int setAllValue=0;
int cnt=0; //记录操作时间变化

void put(int k,int v){
	auto it=mp.find(k);
	if(it!=mp.end()){ //如果find没找到k会返回mp.end() 
		//如果这个key之前就加入过
		it->second.first=v;
		it->second.second=cnt++;
		//要访问unordered_map的key，value要用 ->first ->second
		//要访问pair的第一个元素，第二个元素要用 .first .second 
	}
	else{ //如果之前没有加入过这个key，就要新加一个
		mp[k]={v,cnt++};
	}
} 

void setAll(int v){
	setAllValue=v;
	setAllTime=cnt++;
}

int get(int k){
	auto it=mp.find(k); //先找有没有k这个key
	if(it==mp.end()) {
		return -1; //题目要求的返回-1 
	}
	int val=it->second.first; //把key的值提出来
	int tim=it->second.second; //把填入该值操作对应的时间戳也提出来
	return tim>setAllTime?val:setAllValue;
	//如果tim大于setAllTime证明这个值是在最后一次setAll操作后填入的，没有受上一次setAll操作影响，填的多少就是多少
	//如果小于就是在最后一次setAll操作之前填入，填入的值要被setAllVlue覆盖。 
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	int op;
	int x,y;
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>op;
		if(op==1){
			cin>>x>>y;
			put(x,y);
		}
		else if(op==2){
			cin>>x;
			cout<<get(x)<<endl;
		}
		else if(op==3){
			cin>>x;
			setAll(x);
		}
	}
	return 0; 
}
