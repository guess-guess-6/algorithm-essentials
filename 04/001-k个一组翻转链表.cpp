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
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode* start=head;
        ListNode* end=teamEnd(start,k); //第一组的结束位置
        if(end==nullptr){ //若链表长度<k
            return head;
        }
        head=end; //因为第一组反转后head就来到了end
        reverse(start,end); //start仍旧在原来的节点，但它的next指向变了，指向下一组的开始位置.此时start就是上一组的结束位置
        ListNode* lastTeamEnd=start;//此时start就是上一组的结束位置,上一组结束位置的next也指向下一组的开头位置
        //后面几组的处理时一样的，把第一组单拎出来是因为要变head
        while(lastTeamEnd->next!=nullptr){ //依旧有下一组
            start=lastTeamEnd->next;
            end=teamEnd(start,k);
            if(end==nullptr){ //不够一组的数量了,就不再做这一组的处理了
                return head;
            }
            reverse(start,end);
            lastTeamEnd->next=end; //上一组的结尾要指向这一组的开头（倒序之后的）
            lastTeamEnd=start;
        }
        return head;
    }

    void reverse(ListNode* s,ListNode* e){
        e=e->next;
        ListNode *pre=nullptr,*cur=s,*next=nullptr;
        while(cur!=e){
            next=cur->next;
            cur->next=pre;
            pre=cur;
            cur=next;
        }
        s->next=e;
    }

    ListNode* teamEnd(ListNode* s,int k){  //找到要处理的这一组的结束节点
        while(--k!=0&&s!=nullptr){
            s=s->next; //这里并不会改变外部start的指向
        }
        return s;
    }
};
