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
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        if(headA==nullptr||headB==nullptr){
            return nullptr;
        }
        ListNode* a=headA;
        ListNode* b=headB;
        int diff=0;
        while(a->next!=nullptr){  //这个while的主要目的是让a走到headA的尾节点
            a=a->next;
            diff++; //此处的diff可不是headA的长度
        }
        while(b->next!=nullptr){ //让b也走到尾节点
            b=b->next;
            diff--;
        } //这样最后算出来的diff是A和B节点数的差值（也可以认为是各自到尾节点所要走到步数的差值）
        if(a!=b){
            return nullptr; //先判断尾节点是否相同，如果不同肯定不相交
        }
        //能走到下面的步骤一定是有相交节点的。
        if(diff>=0){ //A比较长,或等长
            a=headA;  //让a永远指向更长的那个
            b=headB;
        }
        else{
            a=headB;
            b=headA;
        }
        diff=diff>0?diff:-diff; //取diff的绝对值
        while(diff>0){
            a=a->next;
            diff--;
        }
        //也可以写成：
        // while(diff--!=0){
        //     a=a->next;
        // }
        while(a!=b){
            a=a->next;
            b=b->next;
        }
        //如果走到相交节点，就结束while循环
        //此时返回a，b均可
        return a;
    }
    ?
//ListNode *getIntersectionNode(ListNode *h1,ListNode *h2){
//    ListNode* a=h1;
//    ListNode* b=h2;
//    while(a!=b){
//        a=a?a->next:h2; //a是空吗，不是空就往下走，是空就走另一个链表
//        b=b?b->next:h1;
//    }
//    return a;
//}

};

