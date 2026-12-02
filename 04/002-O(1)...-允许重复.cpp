class RandomizedCollection {
public:
    unordered_map<int,unordered_set<int>> map;
    vector<int> arr;

    RandomizedCollection() {
        
    }
    
    bool insert(int val) {
        arr.push_back(val);
        auto it=map.find(val);
        if(it==map.end()){
            map[val].insert(arr.size()-1);
            //这一句已经实现了给map[val]对应的value新建一个集合
            return true;
        }
        it->second.insert(arr.size()-1);
        //其实和上边那一句差不多
        return false;
    }
    
    bool remove(int val) {
        auto it=map.find(val);
        if(it==map.end()) return false;
        unordered_set<int>& valset=it->second;
        //此处要加上&，才能保证更改valset时map里对应的集合也被更改
        int valAnyIndex=* valset.begin();
        //valset.begin()会返回一个迭代器，指向valset中的第一个元素，相当于指针了，因此我们要对它加*，解引用才能赋值给一个int变量
        //要注意不能认为valAnyIndex存的是valset里的第一个下标因为valset里的值是无需的，只能看作是取了随便一个下标
        int endValue=arr.back();
        if(val==endValue){ //如果数组尾部元素正好和我们要取出来的元素相等，操作就会简单很多
            valset.erase(arr.size()-1); //直接从集合中把这个下标拿掉就好
            //删除数组尾部元素在后边统一进行
        }
        else{
            unordered_set<int>& endValueSet=map[endValue];
            //同样的方法把数组尾部元素的集合也取出来，也要加引用
            endValueSet.insert(valAnyIndex);
            arr[valAnyIndex]=endValue;
            endValueSet.erase(arr.size()-1);
            valset.erase(valAnyIndex);
        }
        arr.pop_back();
        //最后还要看看移走一个后，该数对应的集合是不是变空了。如果空了，要把它在哈希表中相应的位置也删去
        if(valset.empty()){
            map.erase(it); //这里最好用it而不是val
        }
        return true;
    }
    
    int getRandom() {
        return arr[random()%arr.size()];
    }
};

/**
 * Your RandomizedCollection object will be instantiated and called as such:
 * RandomizedCollection* obj = new RandomizedCollection();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */
