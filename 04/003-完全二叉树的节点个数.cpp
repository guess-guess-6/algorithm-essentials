class Solution {
public:
    int countNodes(TreeNode* root) {
        if(root==nullptr) return 0;
        return f(root,1,mostleft(root,1));
        //往f传的参数有当前计算的树的根节点，当前根节点所在的层数，该二叉树的总层数
    }

    int f(TreeNode* cur,int level,int h){
        if(level==h){
            return 1; //如果节点所在层数==总层数->已经来到了最后一层，该节点是叶节点
        }
        //如果右子树最左侧最后一个节点已经达到总层数
        if(mostleft(cur->right,level+1)==h){
            return (1<<(h-level))+f(cur->right,level+1,h);
            //左子树节点个数(1<<(h-level)-1)+根节点(1)+右子树节点个数
        }
        //如果右子树最左侧最后一个节点没有达到总层数
        else{
            return f(cur->left,level+1,h)+(1<<(h-level-1)); 
            //注意<<比+优先级低，要加括号
        }
    }

    int mostleft(TreeNode* cur,int level){
        while(cur!=nullptr){
            level++;
            cur=cur->left;
        }
        return level-1;
    }
};
