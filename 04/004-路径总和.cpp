class Solution {
public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<vector<int>> ans;
        if(root!=nullptr){
            vector<int> path;
            f(root,targetSum,0,path,ans);
        }
        return ans;
    }
private:
    //因为本来vector的push_back()就是深拷贝(把加入的对象的数据都拷贝一份再加进去)，如果之前加了path之后再改变path也不会影响之前加进去的path，所以不用特别处理。
    //如果是浅拷贝(只是把对象的引用拷贝一份加进去)，加进去path之后再改变path那么之前加进去的也会改变，要再写一个copy函数实现深拷贝，不然在这题中会出错。
    void f(TreeNode* cur,int aim,int sum,vector<int>& path,vector<vector<int>>& ans){ //别忘了加&
        //cur->当前所在节点 aim->目标和是多少（一直是不变的） sum->当前节点之前所有节点加起来的值是多少（不加当前节点） path->存走到当前节点的路径（如果退回去路径内相应也会删除） ans->最终所求的答案，所有符合要求的路径
        if(cur->left==nullptr&&cur->right==nullptr){
            //如果当前节点是叶子节点
            if(cur->val+sum==aim){
                path.push_back(cur->val);
                ans.push_back(path);
                path.pop_back(); //处理完这个节点之后就回退，path里的痕迹也要删除
            }
        }
            //如果不是叶子节点，就要继续往下走，把这个节点加入路径，用递归
        else{
            path.push_back(cur->val);
            if(cur->left!=nullptr){
                f(cur->left,aim,sum+cur->val,path,ans);
            }
            if(cur->right!=nullptr){
                f(cur->right,aim,sum+cur->val,path,ans);
            }
            path.pop_back(); //递归返回，处理完这个节点之后，回退
        }
    }
};
