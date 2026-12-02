#include<iostream>
#include<vector>
using namespace std;

//判断是不是回文串 
bool is(const vector<char> s,int l,int r){
	while(l<r){
		if(s[l]!=s[r]) return false;
		l++;
		r--;
	}
	return true;
}

//i是当前来到的位置，path存的是i位置之前的所有字符排列 
int f(vector<char>& path,int i){
	//符合这个条件说明递归生成好了一个字符串，我们要检查它是不是好串 
	if(i==(int)path.size()){
		int cnt=0;
		int len=path.size();
		for(int l=0;l<len;l++){
			for(int r=l+1;r<len;r++){
				if(is(path,l,r)){
					cnt++;
					if(cnt>1) return 0; 
				}
			}
		}
		//如果cnt没有>1提前返回，来到这里，看cnt是1还是0并返回。 
		return cnt==1?1:0;
	} 
	//字符串还没有生成好，往i位置上填字符 
	else{
		int ans=0;
		path[i]='r';
		ans+=f(path,i+1);
		path[i]='e';
		ans+=f(path,i+1);
		path[i]='d';
		ans+=f(path,i+1);
		return ans;
	} 
}

int num1(int n){
	vector<char> path(n);
	return f(path,0);
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for(int i=1;i<=10;i++){
		cout<<"长度为"<<i<<",答案："<<num1(i)<<"\n"; 
	}
	return 0;
} 
