#include<bits/stdc++.h>
using namespace std;
int binary_search(vector<int> arr,int num){
    int n=arr.size();
    int ans=-1;
    if(n==0) return -1;
    int l=0,r=n-1;
    while(l<=r){
        int m=l+(r-l)/2;
        if(num==arr[m]){
            ans=m;
            return m;
        }
        else if(arr[m]>num){
            r=m-1;
        }
        else{
            l=m+1;
        }
    }
    return ans;
}

int find_left(vector<int> arr,int num){
	int l=0,r=arr.size()-1;
	int m=0;
	int ans=-1;
	while(l<=r){
		m=l+(r-l)/2;
		if(arr[m]>=num){
			r=m-1;
			ans=m;
		}
		else{
			l=m+1;
		}
	}
	return ans;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin>>n;
    vector<int> arr(n);
    for(int i=0;i<n;i++){
    	cin>>arr[i];
    }
    int num;
    cin>>num;
    int pos=binary_search(arr,num);
    if(pos<0){
        cout<<"查找失败！"<<endl;
    }
    else{
        cout<<"查找成功，位置为："<<pos<<endl;
    }
    return 0;
}

