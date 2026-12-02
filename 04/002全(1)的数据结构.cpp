class AllOne {
private:
    struct Bucket{
        unordered_set<string> set;
        int cnt;
        Bucket* last;
        Bucket* next;
        Bucket(const string& s,int c):cnt(c),last(nullptr),next(nullptr){
            set.insert(s);
        }
    };
    Bucket* head;
    Bucket* tail;
    unordered_map<string,Bucket*> map;
    //插入函数，把pos插到cur的后边
    void insert(Bucket* cur,Bucket* pos){
        pos->next=cur->next;
        pos->last=cur;
        cur->next->last=pos;
        cur->next=pos;
    }
    //摘除函数，从链表中摘除cur
    void remove(Bucket* cur){
        cur->last->next=cur->next;
        cur->next->last=cur->last;
        delete cur; //别忘了把cur删掉
    }
public:
    AllOne() {
        head=new Bucket("",0);
        tail=new Bucket("",INT_MAX);
        head->next=tail;
        tail->last=head;
    }
    
    void inc(string key) {
        auto it=map.find(key);
        if(it==map.end()){ //如果之前没有添加过key这个字符串,要把这个字符串加到cnt==1的桶里
            if(head->next->cnt==1){ //如果有cnt==1的桶，加进去就行
                head->next->set.insert(key);
                map[key]=head->next; //别忘了让哈希表指针指向这个桶
            }
            else{ //如果没有cnt==1的桶，要加到链表里
                Bucket* newb=new Bucket(key,1); //顺便把key加进去
                insert(head,newb); //把newb加到head后边
                map[key]=newb;
            }
        }else{ //如果之前就添加过key这个字符串
            //先把这个字符串之前在的桶和这个桶的下一个桶找到
            Bucket* bucket=it->second;
            Bucket* nextbucket=bucket->next;
            if(nextbucket->cnt==bucket->cnt+1){ //如果下一个桶正好比之前的桶的cnt大1，直接挪到后边的桶里
                nextbucket->set.insert(key);
                map[key]=nextbucket;
            }
            else{ //如果不是，要新建桶，再加进去
                Bucket* newb=new Bucket(key,bucket->cnt+1);
                insert(bucket,newb);
                map[key]=newb;
            }
            bucket->set.erase(key); //是搬家，要从之前的桶里离开
            //最后别忘了检查一下搬离的桶是否变为空，空了要删除
            if(bucket->set.empty()){
                remove(bucket);
            }
        }
    }
    
    void dec(string key) { //和inc非常相似的逻辑
        Bucket* bucket=map[key]; //先找到它在的桶
        if(bucket->cnt==1){ //如果这个key只出现了一次，要在哈希表中删掉
            map.erase(key);
        }
        else{ //如果不止出现1次，要搬家
            Bucket* lastbucket=bucket->last; //找到前一个桶
            if(lastbucket->cnt==bucket->cnt-1){
                lastbucket->set.insert(key);
                map[key]=lastbucket;
            }
            else{
                Bucket* newb=new Bucket(key,bucket->cnt-1);
                insert(lastbucket,newb);
                map[key]=newb;
            }
        }
        bucket->set.erase(key);
        if(bucket->set.empty()){
            remove(bucket);
        }
    }
    
    string getMaxKey() {
        return *tail->last->set.begin(); //别忘了解引用，之前遇到过类似的
    }
    
    string getMinKey() {
        return *head->next->set.begin();
    }
};

/**
 * Your AllOne object will be instantiated and called as such:
 * AllOne* obj = new AllOne();
 * obj->inc(key);
 * obj->dec(key);
 * string param_3 = obj->getMaxKey();
 * string param_4 = obj->getMinKey();
 */
