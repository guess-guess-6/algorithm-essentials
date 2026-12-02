class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if(root==nullptr||root==p||root==q){
            return root;
        }
        //这个分支的目的是找到p或者q一个就不用再往下找了，而是往上返回，如果p/q其中一个就是我们要找的公共祖先这样也是正确的。（来到的节点如果是空节点那肯定不用往下找了）
        //如果我们当前来到的节点既不是空，也不是p/q那么我们往他的左右子树找，调用递归
        //l，r只会得到nullptr/p/q nullptr就代表没找到
        //注意不能直接传l，r，会报错
        TreeNode* l=lowestCommonAncestor(root->left,p,q);
        TreeNode* r=lowestCommonAncestor(root->right,p,q);
        //如果左右子树分别找到p，q中的一个，那么root节点就是我们要找的公共节点
        if(l!=nullptr&&r!=nullptr){
            return root;
        }
        //如果左右子树都没找到就返回nullptr
        else if(l==nullptr&&r==nullptr){
            return nullptr;
        }
        //如果一个找到一个没找到，说明公共祖先就是p/q中的一个，返回先找到的那个
        return l==nullptr?r:l;
    }
};
