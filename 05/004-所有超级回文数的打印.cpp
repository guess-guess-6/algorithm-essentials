#include<iostream>
#include<vector>
#include<algorithm>
#include<climits>
#include<cmath>
using namespace std;

long long evenEnlarge(int seed){
        long long ans=seed;
        while(seed!=0){
            ans=ans*10+seed%10;
            seed/=10;
        }
        return ans;
    }

long long oddEnlarge(int seed){
    long long ans=seed;
    seed=seed/10;
    while(seed!=0){
        ans=ans*10+seed%10;
        seed/=10;
    }
    return ans;
    }
    
bool isPalindrome(long long num){
    long long offset=1;
    while(num/offset>=10){
        offset*=10;
    }
    while(num!=0){
        if(num/offset!=num%10){
            return false; // 一旦发现有不一样的就直接返回false
        }
        num=(num%offset)/10; // 把num的头尾都去掉
        offset/=100; //offset还是变成和num一样位数的10^n。 
        }
    return true;
    }

bool check(long long ans,long long l,long long r){
        return ans>=l&&ans<=r&&isPalindrome(ans);
	}


vector<long long> collect(){
	long long l=1;
	long long r=LLONG_MAX;
	long long limit=static_cast<long long>(sqrt((double)r));
	//此处r转为double是因为sqrt有多个重载版本(float,double,long double),long long 没有对应的重载版本
	//如果不手动转，编译器会自动选一个转，可能会产生歧义或精度损失，明确选中double消除歧义 
	//注意 int 也没有sqrt的重载 
	//为什么选double: 因为double足够精确，且很多平台上long double就==double，直接用double就好
	long long seed=1;
	long long enlarge=0;
	vector<long long> ans;
	do{
		enlarge=evenEnlarge(seed);
		if(enlarge<=limit&&check(enlarge*enlarge,l,r)){
			ans.push_back(enlarge*enlarge);
		}
		enlarge=oddEnlarge(seed);
		if(enlarge<=limit&&check(enlarge*enlarge,l,r)){
			ans.push_back(enlarge*enlarge);
		}
		seed++;
	}while(enlarge<limit);
	sort(ans.begin(),ans.end());
	return ans;
}

int main(){
	vector<long long>ans=collect();
	for(long long p:ans){
		cout<<p<<"L"<<",\n";
	}
	cout<<"size:"<<ans.size()<<"\n";
	return 0;
} 
