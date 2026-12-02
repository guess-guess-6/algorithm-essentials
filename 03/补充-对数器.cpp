#include<vector>
#include<random>
#include<iostream>
using namespace std;

//随机生成数组 
template<typename T>
vector<T> randomArray(int n,T v){
	vector<T> arr(n);
	static mt19937 gen(random_device{}());
	uniform_int_distribution<T> dist(1,v);
	for(auto& x:arr){
		x=dist(gen);
	}
	return arr;
}

//#include <vector>
//#include <random>
//using namespace std;
//// 模板版本：元素类型由调用者指定（如 int、long long 等）
//template <typename T>
//vector<T> randomArray(int n, T v) {
//    // 生成长度为 n 的数组，元素默认值初始化
//    vector<T> arr(n);
//
//    // 随机数引擎：mt19937 是梅森旋转算法，质量优于 rand()
//    // static 保证引擎只构造一次，避免每次调用都重新初始化种子
//    // random_device{}() 提供真正的随机种子，避免固定序列
//    static mt19937 gen(random_device{}());
//
//    // 均匀分布：闭区间 [1, v]，每个整数出现概率相同
//    // 用 uniform_int_distribution 而非 % 取模，可避免取模带来的分布偏差
//    uniform_int_distribution<T> dist(1, v);
//
//    // 遍历数组，逐个填入 [1, v] 范围内的随机数
//    for (auto& x : arr) {
//        x = dist(gen);
//    }
//
//    return arr;   // 返回生成的数组
//}

//拷贝数组
template<typename T>
vector<T> copyArray(const vector<T>& arr){
	return arr;
}

//核对答案是否相同 
template<typename T>
bool sameArray(const vector<T>& arr1,const vector<T>& arr2){
	if(arr1.size()!=arr2.size()) return false;
	for(size_t i=0;i<arr1.size();i++){
		if(arr1[i]!=arr2[i]) return false;
	}
	return true;
}

// 返回 [lo, hi] 闭区间内的随机整数
int randInt(int lo, int hi) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(lo, hi);
    return dist(gen);
}


template<typename T>
void swap(vector<T>&arr,int i,int j){
	T temp=arr[i];
	arr[i]=arr[j];
	arr[j]=temp;
}

//以三傻排序为例
//选择排序
void selectionSort(vector<int>& arr){
	int n=arr.size();
	if(n<2) return ;
	for(int i=0;i<n-1;i++){
		int minIndex=i;
		for(int j=i+1;j<n;j++){
			if(arr[j]<arr[minIndex]){
				minIndex=j;
			}
		}
		swap(arr,i,minIndex);
	}
} 

//冒泡排序：
void bubbleSort(vector<int>& arr){
	int n=arr.size();
	if(n<2) return;
	for(int end=n-1;end>0;end--){
		for(int i=0;i<end;i++){
			if(arr[i]>arr[i+1]){
				swap(arr,i,i+1);
			}
		}
	}
} 

//插入排序
void insertionSort(vector<int>& arr){
	int n=arr.size();
	if(n<2) return;
	for(int i=1;i<n;i++){
		for(int j=i-1;j>=0&&arr[j]>arr[j+1];j--){
			swap(arr,j,j+1); 
		}
	}
} 

int main(){
	int N=200;
	int V=1000;
	int testTime=50000;
	cout<<"测试开始"<<endl;
	for(int t=0;t<testTime;t++){
		int n=randInt(0,N-1);
		vector<int> arr=randomArray(n,V);
		vector<int> arr1=copyArray(arr);
		vector<int> arr2=copyArray(arr);
		vector<int> arr3=copyArray(arr);
		selectionSort(arr1);
        bubbleSort(arr2);
        insertionSort(arr3);
        if (!sameArray(arr1, arr2) || !sameArray(arr1, arr3)) {
            std::cout << "出错了!" << std::endl;
            // 当有错了
            // 打印是什么例子，出错的
            // 打印三个功能，各自排序成了什么样
            // 可能要把例子带入，每个方法，去 debug！
        }
	} 
	cout<<"测试结束"<<endl;
	return 0;
}




