class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        //如果找到其中一个节点，不再循环，直接返回
        while(root->val!=p->val&&root->val!=q->val){
            //如果这个节点的值在两个值中间，跳出循环直接返回
            if(root->val<max(p->val,q->val)&&root->val>min(p->val,q->val)){
                break;
            }
            //左移或右移
            root=root->val<min(p->val,q->val)?root->right:root->left;
        }
        return root;
    }
};
