class RandomizedSet {
public:
    unordered_map<int,int> map;
    vector<int> arr;

    RandomizedSet() {
        
    }
    
    bool insert(int val) {
        if(map.find(val)!=map.end()){
            return false;
        }
        map[val]=arr.size();
        arr.push_back(val);
        return true;
    }
    
    bool remove(int val) {
        if(map.find(val)==map.end()) return false;
        int valueIndex=map[val]; //找到该元素在数组中的下标
        int endValue=arr.back(); //找到数组中最后一个元素的值
        arr[valueIndex]=endValue; //将数组中这个位置的值覆盖为最后一个元素的值
        map[endValue]=valueIndex; //哈希表中endValue对应的下标也要改
        map.erase(val); //在哈希表中删除要删除的值
        arr.pop_back(); //删掉数组中最后一个位置的元素
        return true;
    }
    
    int getRandom() {
        return arr[rand()%(int)arr.size()];
        //rand()会随机返回一个[0,INT_MAX]间的非负数，无论这个数是多少%arr.size()之后，最终只会落在区间[0,arr.size())，刚好是arr所有下标的范围。
        //因为arr.size()返回的是size_t(无符号类型)，rand()返回的是int类型，防止出错，强转一下。
        //上述写法并不是严格均匀，但是差别很微小，可以应付这个题目
        //如果严格均匀，可以这样写
        // static me19937 rng(random_device{}());
        // uniform_int_distribution<int> dist(0,srr.size()-1);
        // return arr[dist(rng)];
        //都写函数内就行
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */
