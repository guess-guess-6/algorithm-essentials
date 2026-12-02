/**
 * struct ListNode {
 *	int val;
 *	struct ListNode *next;
 *	ListNode(int x) : val(x), next(nullptr) {}
 * };
 */
class Solution {
public:
    /**
     * 代码中的类名、方法名、参数名已经指定，请勿修改，直接返回方法规定的值即可
     *
     * 
     * @param lists ListNode类vector 
     * @return ListNode类
     */
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // write code here
        auto cmp=[](ListNode* a,ListNode* b)->bool{
            return a->val>b->val;
        };
        priority_queue<ListNode*,vector<ListNode*>,decltype(cmp)> heap(cmp);
        for(ListNode* h:lists){
            if(h!=nullptr){
                heap.push(h);
            }
        }
        if(heap.empty()) return nullptr;
        ListNode* h=heap.top();
        ListNode* pre=h;  //pre指向的永远是已经合并好的链表的最后一个元素
        if(pre->next!=nullptr){
            heap.push(pre->next);
        }
        while(!heap.empty()){
            ListNode* cur=heap.top();
            heap.pop();
            pre->next=cur;
            pre=cur;
            if(cur->next!=nullptr){
                heap.push(cur->next);
            }
        }
        return h;
    }
};
