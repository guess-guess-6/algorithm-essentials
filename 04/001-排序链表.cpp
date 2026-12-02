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
    ListNode* sortList(ListNode* head) {
        //先计算出链表的节点数
        int n=0;
        ListNode* cur=head;
        while(cur!=nullptr){
            n++;
            cur=cur->next;
        }
        //要一组一组地进行merge，每一组有左半部分和右半部分,l1~r1->左半部分,l2~r2->右半部分
        //next->指向下一组的开头，lastTeamEnd->指向上一组的结尾
        ListNode *l1,*r1,*l2,*r2,*next,*lastTeamEnd; //一次性声明多个时，*跟着变量走而不是跟着类型走
        for(int step=1;step<n;step<<=1){ //n<=1时根本不会进这个循环，会直接执行后边的代码，返回head
            //每一轮的第一组都要决定链表的头（head）,比较特殊，所以单独处理
            l1=head;
            r1=findEnd(l1,step);
            l2=r1->next; //因为step<n,每一轮的第一组的右半部分都不可能为空，所以不用讨论l2为空的情况
            r2=findEnd(l2,step);
            next=r2->next; //可能为空
            r1->next=nullptr;
            r2->next=nullptr;
            merge(l1,r1,l2,r2);
            head=start;
            lastTeamEnd=end;
            while(next!=nullptr){
                l1=next;
                r1=findEnd(l1,step);
                l2=r1->next;
                if(l2==nullptr){ //如果只有左半部分，就不用merge了,也不可能会有下一组了，直接break
                    lastTeamEnd->next=l1; //把左半部分连到上一组的结尾
                    break;
                }
                r2=findEnd(l2,step);
                next=r2->next;
                r1->next=nullptr;
                r2->next=nullptr;
                merge(l1,r1,l2,r2);
                lastTeamEnd->next=start; //排好后和上一组的结尾连起来
                lastTeamEnd=end; //再改变上一组结尾的位置
            }
        }
        return head;
    }

    ListNode* findEnd(ListNode* s,int k){
        while(s->next!=nullptr&&--k!=0){
            //判断s.next是否为空 是为了处理右半部分数量不够step的情况
            //如果不够，有多少就返回多少作为右半部分
            s=s->next;
        }
        return s;
    }

    ListNode* start;
    ListNode* end;

    void merge(ListNode* l1,ListNode* r1,ListNode* l2,ListNode* r2){
        //l1就代表左半部分的头节点，l2代表右半部分的头节点
        //此时的左半部分和右半部分都是分别有序的
        ListNode* pre; //不用赋值为空，冗余，因为后边接着就给它赋值了
        //先找一个数值小的做这以段的头节点
        if(l1->val<=l2->val){ //等于号在这个分支->保证稳定性
            start=l1;
            pre=l1;  //pre一直指向整体merge后要得到的链表的已经排好的最后一个节点
            l1=l1->next;
        }
        else{
            start=l2;
            pre=l2;
            l2=l2->next;
        }
        //继续处理后边的
        while(l1!=nullptr&&l2!=nullptr){
            if(l1->val<=l2->val){
                pre->next=l1;
                pre=l1; //先把pre挪l1再把l1往后挪
                l1=l1->next;
            }
            else{
                pre->next=l2;
                pre=l2;
                l2=l2->next;
            }
        }
        if(l1!=nullptr){ //直接把剩下的连到后边
            pre->next=l1;
            end=r1;
        }
        else{
            pre->next=l2;
            end=r2;
        }
    }

