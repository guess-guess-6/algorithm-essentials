/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

const int MAXN=20001;
TreeNode* queue1[MAXN];
int l;
int r;

class Solution {
public:
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        if(root!=nullptr){
            l=0;
            r=0;
            queue1[r++]=root;
            bool reverse=false;
            while(l<r){
                int size=r-l;
                vector<int> list;
                for(int i=reverse?r-1:l,j=reverse?-1:1,k=0;k<size;k++,i+=j){
                    TreeNode* cur=queue1[i];
                    list.push_back(cur->val);
                }
                //上边的循环只是把队列中元素的值写入数组，下边的循环才是更改队列元素
                for(int i=0;i<size;i++){
                    TreeNode* cur=queue1[l++];
                    if(cur->left!=nullptr){
                        queue1[r++]=cur->left;
                    }
                    if(cur->right!=nullptr){
                        queue1[r++]=cur->right;
                    }
                }
                ans.push_back(list);
                reverse=!reverse;
            }
        }
        return ans;
    }
};
