struct TreeNode {
    int val;
	TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
   };

class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> ans; //存最终的答案
        if(root!=nullptr){
            queue<TreeNode*> q; //在队列里遍历一遍二叉树
            unordered_map<TreeNode*,int> levels; //记录每个节点所在的层数
            //根节点要提前处理
            q.push(root);
            levels[root]=0;
            while(!q.empty()){
                TreeNode* cur=q.front();
                q.pop();
                int level=levels[cur]; //后面要通过这个level推它左右孩子的level
                if((int)ans.size()==level){ //如果ans当前的大小（指其中一维数组的数量）==当前节点的层数，就要新开一个一维数组存新的一层节点
                ans.push_back(vector<int>());
                }
                ans[level].push_back(cur->val); //把当前节点的值存进ans去
                //左右节点不为空就进队列
                if(cur->left!=nullptr){
                    q.push(cur->left);
                    levels[cur->left]=level+1;
                }
                if(cur->right!=nullptr){
                    q.push(cur->right);
                    levels[cur->right]=level+1;
                }
            }
        }
        return ans;
    }
};
