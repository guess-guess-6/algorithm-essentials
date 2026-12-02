class MedianFinder {
public:
    priority_queue<int> maxHeap;
    priority_queue<int,vector<int>,greater<int>> minHeap;

    void balance(){ //调整大根堆和小根堆里数字的数量，使两个堆里最多只能差一个数
        if(abs((int)maxHeap.size()-(int)minHeap.size())==2){ //差的数目只要到2就调
        //maxHeap.size()返回的是size_t(unsighed long long 无符号类型)，abs函数没有unsighed版本的重载，不强转可能会溢出。
            if(maxHeap.size()>minHeap.size()){
                minHeap.push(maxHeap.top());
                maxHeap.pop();
            }
            else{
                maxHeap.push(minHeap.top());
                minHeap.pop();
            }
        }

    }
    
    MedianFinder() {
        
    }
    
    void addNum(int num) {
        if(maxHeap.empty()||maxHeap.top()>=num){
            maxHeap.push(num);
        }
        else{
            minHeap.push(num);
        }
        balance(); //每往堆里加一个数就要调整一下，时刻保持两个堆里数的数量是相差不过1的，这样才能在findMedian时取到正确的中位数。
    }
    
    double findMedian() { //分奇数偶数
        if(maxHeap.size()==minHeap.size()){
            return (double)(maxHeap.top()+minHeap.top())/2;
            //别忘了转为浮点数类型
        }
        else{
            return maxHeap.size()>minHeap.size()?maxHeap.top():minHeap.top();
        }
    }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */
