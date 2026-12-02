#include<bits/stdc++.h>
using namespace std;

const int BASE=10;    //这两个量可以根据题意自行修改 
const int MAXN=10001;
int arr[MAXN];
int help[MAXN];
int cnts[BASE];
int n;

int bits(int number){  //计算在BASE进制下，number的位数 
	int ans=0;
	while(number>0){
		ans++;
		number/=BASE;
	}
	return ans;
}

//核心函数 
void radixSort(int m){      
	for(int offset=1;m>0;offset*=BASE,m--){
		memset(cnts,0,sizeof(cnts));  //memset(目标内存的起始地址，要填充的值，要填充的字节数)	把从cnts开始，往后sizeof(cnts)个字节全部填充为0
		//这个函数只能用来置0或-1，绝不能置1，2......其他值，常用于清零数组。
	 	for(int i=0;i<n;i++){
	 		cnts[(arr[i]/offset)%BASE]++;
		}
		for(int i=1;i<BASE;i++){
			cnts[i]=cnts[i]+cnts[i-1];
		} 
		for(int i=n-1;i>=0;i--){
			help[--cnts[(arr[i]/offset)%10]]=arr[i];
		}
		for(int i=0;i<n;i++){
			arr[i]=help[i];
		}
	}
}

void sortArr(){
	int minval=arr[0];
	for(int i=0;i<n;i++){
		minval=min(minval,arr[i]);
	}
	int maxval=arr[0];
	for(int i=0;i<n;i++){
		arr[i]-=minval;
		maxval=max(maxval,arr[i]);
	}
	radixSort(bits(maxval));
	for(int i=0;i<n;i++){
		arr[i]+=minval;
	}
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>arr[i];
	}
	sortArr();
	for(int i=0;i<n;i++){
		cout<<arr[i]<<" ";
	}
	cout<<endl;
	return 0;
} 
