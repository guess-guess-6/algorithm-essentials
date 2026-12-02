class FreqStack {
private:
    int topTimes=0; //记录总共出现的最大次数
    unordered_map<int,vector<int>> cntValue;
    unordered_map<int,int> valueTimes;

public:
    FreqStack() {
        
    }
    
    void push(int val) {
        int curTimes=++valueTimes[val]; //把val当前出现的次数取出，如果valueTimes里原本没有val这个key，会自动默认构造一个，int默认为0，再加1。
        cntValue[curTimes].push_back(val); 
        topTimes=max(topTimes,curTimes); //别忘了更新一下topTimes的值
    }
    
    int pop() {
        vector<int>& topTimeValues=cntValue[topTimes]; //取出出现次数最多的数字组成的数组
        int ans=topTimeValues.back(); //从数组最后取才能达到取最接近栈顶的元素的效果
        topTimeValues.pop_back(); //因为创建topTimeValues是用了引用，这里改topTimeValues原数组也会被更改
        //检查
        if(topTimeValues.empty()){
            cntValue.erase(topTimes);
            topTimes--;
        }
        if(--valueTimes[ans]==0){ //别忘了先减去1再判断删去一次后的次数是否为0
            valueTimes.erase(ans);
        }
        return ans;
    }
};

/**
 * Your FreqStack object will be instantiated and called as such:
 * FreqStack* obj = new FreqStack();
 * obj->push(val);
 * int param_2 = obj->pop();
 */
