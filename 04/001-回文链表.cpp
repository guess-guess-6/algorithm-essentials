/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    bool isPalindrome(ListNode* head) {
        if(head==nullptr||head->next==nullptr){ //如果只有0个或者1个节点链表必然是回文的
            return true;
        }
        //用快慢指针找中点
        ListNode *slow=head,*fast=head;
        while(fast->next!=nullptr&&fast->next->next!=nullptr){ 
            //fast->next==nullptr是节点为奇数的链表的停止状态，fast->next->next==nullptr是节点数为偶数时的状态
            slow=slow->next;
            fast=fast->next->next;
        }
        //翻转slow后边的节点
        ListNode* pre=slow;
        ListNode* cur=pre->next;
        ListNode* next=nullptr;
        pre->next=nullptr; //让slow节点的next指向nullptr
        while(cur!=nullptr){
            next=cur->next;
            cur->next=pre;
            pre=cur;
            cur=next;
        }
        //最后pre留在了最有侧的节点上
        //比对是否有不一样的
        bool ans=true;
        ListNode* left=head;
        ListNode* right=pre;
        while(left!=nullptr&&right!=nullptr){
            //奇数个时一起指向nullptr，偶数个时left先指向nullptr
            if(left->val!=right->val){
                ans=false;
                break; //不要直接返回false，因为我们还要还原链表
            }
            left=left->next;
            right=right->next;
        }
        //把链表调回原始状态
        cur=pre->next;
        pre->next=nullptr;
        next=nullptr;
        while(cur!=nullptr){
            next=cur->next;
            cur->next=pre;
            pre=cur;
            cur=next;
        }
        return ans;
    }
};
