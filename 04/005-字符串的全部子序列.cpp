#include <unordered_set>
class Solution {
public:
    //i是遍历s时当前走到的位置
    void f(const string& s,int i,string& path,unordered_set<string>& set){
        //如果已经遍历到了s的最后，一个完整的path已经形成，加入到set里。
        if(i==(int)s.size()){
            set.insert(path);
        }
        else{
            //如果还没有遍历完s，就把当前字符加进path再往下调递归->选择当前字符，然后再从path里去掉这个字符，再往下调递归->不选择当前字符
            path.push_back(s[i]);
            f(s,i+1,path,set);  //选
            path.pop_back();
            f(s,i+1,path,set);  //不选
        }
    }
    
    vector<string> generatePermutation(string s) {
        unordered_set<string> set;
        string path;
        f(s,0,path,set);
        return vector<string>(set.begin(),set.end());
        //把set里所有元素按顺序依次拷贝，构造出一个新的vector<string>.
    }
};


//不需要擦除路径的改进： 
//class Solution {
//public:
//    //size是标志path加了几个元素的
//    void f(const string& s,int i,vector<char>& path,int size,unordered_set<string>& set) {
//        if(i==(int)s.size()){
//            set.insert(string(path.begin(),path.begin()+size));
//        }
//        else{
//            path[size]=s[i]; //这里是把s[i]加到path[size]处了,一定是加到size处，而不是加到path的最后
//            f(s,i+1,path,size+1,set); //调用递归是往size后面的位置再加元素->选s[i]
//            f(s,i+1,path,size,set); //调用递归，i+1了也就是s往后一位了，但是size仍然没有变，就是要让后面的元素加到size之后，把上边加到size位置的s[i]覆盖掉->不选s[i]
//        }
//    }
//
//    vector<string> generatePermutation(string s) {
//        unordered_set<string> set;
//        vector<char> path(s.size());
//        f(s,0,path,0,set);
//        return vector<string>(set.begin(),set.end());
//    }
//};
