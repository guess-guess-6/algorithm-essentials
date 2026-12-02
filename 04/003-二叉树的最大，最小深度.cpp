//class Solution {
//public:
//    int maxDepth(TreeNode* root) {
//        return root==nullptr?0:max(maxDepth(root->left),maxDepth(root->right))+1;
//    }
//};

//最小深度：
class Solution {
public:
    int minDepth(TreeNode* root) {
        if(root==nullptr) return 0;
        if(root->left==nullptr&&root->right==nullptr) return 1; //是叶节点
        int ldeep=INT_MAX;
        int rdeep=INT_MAX;
        if(root->left!=nullptr){
            ldeep=minDepth(root->left);
        }
        if(root->right!=nullptr){
            rdeep=minDepth(root->right);
        }
        return min(ldeep,rdeep)+1;
    }
}; 
