/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode(int x) : val(x), next(NULL) {}
 * };
 */
class Solution {
public:
    ListNode *detectCycle(ListNode *head) {
        if(head==nullptr||head->next==nullptr||head->next->next==nullptr){
            //如果只有零个/一个节点一定没有环，如果有两个节点想要有环第二个节点也不可能是指向nullptr的
            return nullptr;
        }
        ListNode* slow=head->next;
        ListNode* fast=head->next->next;
        //如果上边让slow和fast都从head开始，下面的循环一次都不会进，所以让它们先走一次再进循环，因为上边已经排除了只有一个节点和只有两个节点没有环的情况，可以让fast直接往后跳两个节点
        while(slow!=fast){
            if(fast->next==nullptr||fast->next->next==nullptr){
                //如果有环fast是走不出去的
                return nullptr;
            }
            slow=slow->next;
            fast=fast->next->next;
        }
        //出循环时fast和slow在同一节点
        fast=head;
        while(slow!=fast){
            slow=slow->next;
            fast=fast->next;
        }
        //出循环时slow和fast再次相遇
        return slow;
    }
};
