int yes;
int no;

class Solution {
public:
    int rob(TreeNode* root) {
        f(root);
        return max(yes,no);
    }

private:
    void f(TreeNode* cur){
        if(cur==nullptr){
            yes=0;
            no=0;
        }else{
            int y=cur->val; //偷cur
            int n=0;  //不偷cur
            f(cur->left);
            y+=no; //no此时是不偷cur->left这个节点时，对cur的左子树进行打家劫舍的最大值，如果要偷cur只能选择+no
            n+=max(yes,no); //不偷cur的话，cur的左子树可偷可不偷，找最大的就行
            //cur的右子树同理
            f(cur->right);
            //此时y和n还是上边的y和n，但是全局变量yes和no在调用f(cur->right)时就改变了。
            y+=no;
            n+=max(yes,no);
            yes=y; //最后要变一下yes和no的值，便于返回给递归调用的上层函数，如果已经是最上一层了那么此时yes和no就是最终答案了。
            no=n;
        }
    }
};
