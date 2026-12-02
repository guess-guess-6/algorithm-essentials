class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string builder;
        if(root!=nullptr){
            builder+=to_string(root->val);
            builder+=","; //别忘了加逗号
            queue<TreeNode*> que;
            que.push(root);
            while(!que.empty()){
                TreeNode* cur=que.front();
                que.pop();
                if(cur->left!=nullptr){
                    builder+=to_string(cur->left->val);
                    builder+=",";
                    que.push(cur->left);
                }
                else{
                    builder+="#,"; //是空的话别忘了加上#
                }
                if(cur->right!=nullptr){
                    builder+=to_string(cur->right->val);
                    builder+=",";
                    que.push(cur->right);
                }
                else{
                    builder+="#,";
            }
        }
    }
    return builder;
}

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        if(data.empty()) return nullptr;
        //把data切分，放到vector里
        vector<string> nodes;
        size_t start=0;
        for(size_t i=0;i<data.size();i++){
            if(i==data.size()||data[i]==','){
                if(i>start){
                    nodes.push_back(data.substr(start,i-start));
                }
                start=i+1;
            }
        }
        //开始建树
        int index=0;
        TreeNode* root=generate(nodes[index++]); 
        queue<TreeNode*> que;
        que.push(root);
        while(!que.empty()){
            TreeNode* cur=que.front();
            que.pop();
            cur->left=generate(nodes[index++]);  //左右节点被建出来然后连到树上
            cur->right=generate(nodes[index++]);
            if(cur->left!=nullptr){
                que.push(cur->left);
            }
            if(cur->right!=nullptr){
                que.push(cur->right);
            }
        }
        return root;
    }

    TreeNode* generate(const string& val){ //记住括号里这个写法
        return val=="#"?nullptr:new TreeNode(stoi(val));
    }
};

