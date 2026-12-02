class Solution {
public:
    int where;

    int solve(string s) {
        where=0;
        int ans=f(s,0);
        return ans;
    }

    //要通过牛客的这个测试nums里用int就足够，保险一点可以用long long，因为题目是保证计算结果是在整型范围内，式子里还有*呢，数据量再大一些可能中间过程会出现溢出。
    int f(const string& s,int i){ //i是当前f从s的哪个位置开始处理
        vector<int> nums;
        vector<char> ops;
        int cur=0; //用来将s里的数字字符转为数字
        //while里两个条件对应的都是当前层结束的情况
        while(i<(int)s.size()&&s[i]!=')'){
            if(s[i]>='0'&&s[i]<='9'){
                cur=cur*10+(s[i++]-'0'); //可能要经历好几个i位置才能确定一个最终的cur
                //此处就算一个完整的cur已经处理好了也不会单独压到栈里，压栈操作一般是一次压一个数加一个操作符
            }
            else if(s[i]!='('){
                //s[i]是 +-*/ 的情况
                push(nums,ops,cur,s[i++]); //把之前处理好的cur和操作符一起压进栈
                cur=0; //压完之后cur千万不要忘了清零啊，不然就不是每次读入一个数的效果了。
            }
            else{ //遇到左括号了
                cur=f(s,i+1); //从左括号下一个位置开一轮,f会返回括号里计算的结果，把它给cur，因为括号两侧都是运算符。
                i=where+1;
                //嵌套的一轮f走完之后要让i走到右括号的下一个位置继续处理s，结合下面对where的解释理解
            }
        }
        //注意，下面的代码是在while之外的，也就是说i此时要么在s末尾再往后一个位置（s都遍历完了），要么在右括号位置（一个括号内的表达式遍历完了）。
        push(nums,ops,cur,'+'); //一般最后都是数字结尾，所以最后的数字还没有被压入栈，这里手动压入，'+'就是起一个占位作用，不会影响结果。
        where=i; //这里是真正改变where值的地方，让where指向右括号所在位置。
        return compute(nums,ops); //这是把这层f形成的栈里的数字和运算符进行计算后返回一个数字给上层。
    }

    //push处理后，最后到栈里的只有+-
    void push(vector<int>& nums,vector<char>& ops,int cur,char op){
        int n=(int)nums.size(); //因为nums和ops的push操作是同步的，所以这里的n既是nums的大小也是ops的大小
        if(n==0||ops[n-1]=='-'||ops[n-1]=='+'){
            //只有这三种情况可以直接加进去：nums和ops还没有加过东西或ops中最后一个操作符是加号或是减号
            //因为 */ 的优先级更高，如果ops最后一个操作符是 */ 的话，要把当前的cur和nums中最后一个数计算后再加进去
            nums.push_back(cur);
            ops.push_back(op);
        }
        else{
            int topnum=nums[n-1];
            char topop=ops[n-1];
            if(topop=='*'){
                nums[n-1]=topnum*cur; //计算完直接覆盖掉
            }
            else{
                nums[n-1]=topnum/cur;
            }
            ops[n-1]=op;
        }
    }

    int compute(vector<int>& nums,vector<char>& ops){
        int n=(int)nums.size();
        int ans=nums[0];
        for(int i=1;i<n;i++){
            ans+=ops[i-1]=='+'?nums[i]:-nums[i];
        }
        return ans;
    }
};
