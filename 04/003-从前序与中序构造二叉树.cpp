class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        if(preorder.empty()||inorder.empty()||preorder.size()!=inorder.size()){
            return nullptr;
        }
        unordered_map<int,int> map;
        for(int i=0;i<(int)inorder.size();i++){
            map[inorder[i]]=i;
        }
        return f(preorder,0,preorder.size()-1,inorder,0,inorder.size()-1,map);
        //调用f函数构造整个二叉树，f函数要求传入对应的先序遍历和后序遍历序列（这个是算整个二叉树所以都是整个序列，但后边算左右子树都只是序列里的一部分，所以要传对应左右下标）
    }
private:
    TreeNode* f(vector<int>& preorder,int l1,int r1,vector<int>& inorder,int l2,int r2,unordered_map<int,int>& map){
        if(l1>r1) return nullptr;
        TreeNode* head=new TreeNode(preorder[l1]); //此时传入的preorder的最左侧值对应的一定是当前构造树的根节点
        if(l1==r1) return head; //说明只有根节点这一个节点或者是到叶节点了，
        int k=map[preorder[l1]]; //找到preorder[l1]这个值在inorder中对应的下标，一定是唯一的。
        //找到k那么我们就对应的可以找到以head为头的树的左右子树在inorder中对应的下标，也可以得到左右子树的节点个数，进而推出在preorder中左右子树对应下标，然后就可以递归调用f，建左右子树
        head->left=f(preorder,l1+1,l1+k-l2,inorder,l2,k-1,map);
        //              k-l2是左子树的节点个数
        head->right=f(preorder,l1+k-l2+1,r1,inorder,k+1,r2,map);
        return head;
    }
};
