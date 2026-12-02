const int MAXN=20001;
TreeNode* my_queue[MAXN];
int l;
int r;
class Solution{
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        if(root!=nullptr){
            l=0;
            r=0;
            my_queue[r++]=root;
            while(l<r){ //如果l==r->队列里面没有元素了
                int size=r-l; //是当前队列里的节点数，也是二叉树该层的节点数
                vector<int> list; //开一个一维数组存这一层的节点的值
                //每一层的节点都是先进队列再进答案数组
                //每一整个for循环实现了把上一层节点都弹出队列，下层节点都加入队列
                for(int i=0;i<size;i++){  //这一层有几个节点就会做几次
                    TreeNode* cur=my_queue[l++]; //l++相当于把节点弹出去了
                    list.push_back(cur->val); //把这个节点的值加到答案里
                    if(cur->left!=nullptr){
                        my_queue[r++]=cur->left;
                    }
                    if(cur->right!=nullptr){
                        my_queue[r++]=cur->right;
                    }
                }
                ans.push_back(list);
            }
        }
        return ans;
    }
};

