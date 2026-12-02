//先序遍历版： 

class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string builder;
        f(root,builder);
        return builder;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        queue<string> vals; //用来存被分割后的字符串
        size_t start=0; //因为data.size()返回的是size_t类型（可看作unsigned long long）,也可以把data.size()强转为其他类型，但这题这样写还可以防止溢出
        for(size_t i=0;i<=data.size();i++){
            //i是要有==data.size()的时候的，不然没办法正确地把data里每一个有效元素放到队列里
            if(i==data.size()||data[i]==','){
                if(i>start){
                    vals.push(data.substr(start,i-start));
                }
                start=i+1;
            }
        }
        return g(vals);
    }

private:
    void f(TreeNode* root,string& builder){ //此函数中的builder改变外部的builder也会改变，所以这个函数不需要加什么返回值
        if(root==nullptr){
            builder+="#,";
        }
        else{
            builder+=to_string(root->val);
            builder+=",";
            f(root->left,builder); //先序遍历，当前节点弄完再去看他的左右子树
            f(root->right,builder);
        }
    }

    TreeNode* g(queue<string>& vals){  //别忘了这里也要传引用
        string cur=vals.front();
        vals.pop(); //一层递归会处理好一个节点，相应的元素要从队列中去掉方便后续处理其他元素
        if(cur=="#"){
            return nullptr;
        }
        else{
            TreeNode* head=new TreeNode(stoi(cur));
            head->left=g(vals);
            head->right=g(vals);
            return head;
        }
    }
};

//后序遍历版：
class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string builder;
        f(root,builder);
        return builder;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        queue<string> q;
        size_t start=0;
        for(size_t i=0;i<=data.size();i++){
            if(i==data.size()||data[i]==','){ //注意这里必须是单引号，因为data[i]是字符类型
                if(i>start){
                    q.push(data.substr(start,i-start));
                }
                start=i+1;
            }
        }
        stack<string> vals; //把队列换成栈，将队列的元素倒入栈
        //在队列里的元素是二叉树的后序遍历 左 右 根
        //倒进栈之后从栈顶依次弹出的元素顺序是 根 右 左，之后我们就按照这个顺序建二叉树
        while(!q.empty()){
            vals.push(q.front());
            q.pop();
        }
        return g(vals);
    }

private:

    void f(TreeNode* root,string& builder){
        if(root==nullptr){
            builder+="#,";
        }
        else{
            f(root->left,builder);
            f(root->right,builder);
            builder+=to_string(root->val);
            builder+=",";
        }
    }

    TreeNode* g(stack<string>& vals){
        string cur=vals.top();
        vals.pop();
        if(cur=="#"){
            return nullptr;
        }
        else{
            TreeNode* head=new TreeNode(stoi(cur)); //根
            head->right=g(vals);   //右
            head->left=g(vals);  //左
            return head;
        }
    }    
}; 

