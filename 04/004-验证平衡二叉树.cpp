bool balance; 

class Solution {
public:
    bool isBalanced(TreeNode* root) {
        balance=true; //因为balance是全局变量，防止每次调用时被上次调用遗留下来的balance的值影响，我们每次都把balance重设为true
        height(root);
        return balance;
    }

    //该函数是计算传入的树的层数，在计算过程中我们可以判断每个结点是否符合平衡二叉树的要求，如果发现不符合就把balance设为false，且该函数只能把balance设为false不能变回true,最终树的层数不重要，重要的是balance的取值。
    int height(TreeNode* cur){ 
        if(!balance||cur==nullptr) return 0;
        //把balance放在此处只是想让该函数发现balance==false后尽快返回，balance==false后返回的层数是多少都无所谓了，所以也不用担心会使height计算错误。
        int lh=height(cur->left);
        int rh=height(cur->right);
        if(abs(lh-rh)>1) balance=false;
        return max(lh,rh)+1;  //千万别忘了加一
        //虽然我们最后要的结果不是二叉树的层数，但计算层数的函数要写对，不然balance也无法获得正确的值。
    }
};
