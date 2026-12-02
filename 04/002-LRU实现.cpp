class LRUCache {
    struct DoubleNode{
        int key;
        int val;
        DoubleNode* last;
        DoubleNode* next;
        DoubleNode(int k,int v):key(k),val(v),last(nullptr),next(nullptr){}
    };
    struct DoubleList{
        DoubleNode* head=nullptr;
        DoubleNode* tail=nullptr;

        //在链表里加入新节点,不用考虑别的，就是在最后加上一个节点的实现
        void addNode(DoubleNode* newNode){
            if(!newNode) return;
            if(head==nullptr){
                head=newNode;
                tail=newNode;
            }else{
                tail->next=newNode;
                newNode->last=tail;
                tail=newNode;
                //此处不用特意写newNode->next=nullptr,因为构造newNode时就已经把它的next指向nullptr了
            }
        }

        //把某个节点移到链表尾部
        void moveNodeToTail(DoubleNode* node){
            if(node==tail) return;
            if(node==head){
                head=node->next;
                head->last=nullptr;
            }
            else{
                node->last->next=node->next;
                node->next->last=node->last;
            }
            tail->next=node;
            node->last=tail;
            node->next=nullptr;
            tail=node;
        }

        //把链表当前的头节点删除
        DoubleNode *removeHead(){
            if(!head) return nullptr;//如果链表为空
            DoubleNode *ans=head; //链表不为空
            if(head==tail){ //若只有一个节点
                head=nullptr;
                tail=nullptr;
            }
            else{
                head=ans->next;
                ans->next=nullptr;
                head->last=nullptr;
            }
            return ans; //这里要返回被移除的节点，方便后续找到其对应的key，在哈希表里删去
        }
    };

    unordered_map<int,DoubleNode*> keyNodeMap;
    DoubleList nodeList;
    int cap;

public:
    LRUCache(int capacity) {
       cap=capacity; 
    }
    
    int get(int key) {
        auto it=keyNodeMap.find(key);
        if(it==keyNodeMap.end()){  //没有对应的key
            return -1;
        }
        DoubleNode* ans=it->second;
        nodeList.moveNodeToTail(ans); //把找到的节点移到链表尾部
        return ans->val;
    }
    
    void put(int key, int value) {
        auto it=keyNodeMap.find(key);
        if(it!=keyNodeMap.end()){
            DoubleNode* node=it->second;
            node->val=value;
            nodeList.moveNodeToTail(node); //别忘了把更新值之后的节点放在链表尾部
        }
        else{
            if((int)keyNodeMap.size()==cap){//因为unordered_map::size()返回的是unsigned long long 类型，cap是int类型，所以要强转一下再看是否相等
                DoubleNode* removed=nodeList.removeHead();
                if(removed){
                    keyNodeMap.erase(removed->key); //在哈希表中也删除
                }
            }
            DoubleNode* newNode=new DoubleNode(key,value);
            keyNodeMap[key]=newNode; //加到哈希表中
            nodeList.addNode(newNode);

        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
