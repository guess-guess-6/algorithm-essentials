const int MAXN=101;
TreeNode* q[MAXN];
int l;
int r;

class Solution {
public:
    bool isCompleteTree(TreeNode* root) {
        if(root==nullptr) return true;
        l=0;
        r=0;
        q[r++]=root;
        bool leaf=false;
        while(l<r){
            TreeNode* cur=q[l++];
            if((cur->left==nullptr&&cur->right!=nullptr)||(leaf&&(cur->left!=nullptr||cur->right!=nullptr))){
                return false;
            }
            if(cur->left!=nullptr){
                q[r++]=cur->left;
            }
            if(cur->right!=nullptr){
                q[r++]=cur->right;
            }
            if(cur->left==nullptr||cur->right==nullptr){
                leaf=true;
            }
        }
        return true;
    }
};
