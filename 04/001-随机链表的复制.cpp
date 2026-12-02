/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
*/

class Solution {
public:
    Node* copyRandomList(Node* head) {
        if(head==nullptr){
            return nullptr;
        }
        Node* cur=head;
        Node* next=nullptr;
        while(cur!=nullptr){
            next=cur->next;
            cur->next=new Node(cur->val);
            cur->next->next=next;
            cur=next;
        }
        cur=head;
        Node* copy=nullptr;
        //设置新节点的random
        while(cur!=nullptr){
            next=cur->next->next;
            copy=cur->next;
            copy->random=cur->random==nullptr?nullptr:cur->random->next; //cur->random可能为nullptr
            cur=next;
        }

        cur=head;
        Node* ans=cur->next;
        //新旧节点分离
        while(cur!=nullptr){
            next=cur->next->next;
            copy=cur->next;
            copy->next=next!=nullptr?next->next:nullptr; //注意next可能为nullptr
            cur->next=next;
            cur=next;
        }
        return ans;
    }
};
