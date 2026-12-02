class Solution {
public:
    int where;

    string countOfAtoms(string formula) {
        where=0;
        map<string,int> m=f(formula,0);
        string ans;
        for(auto it=m.begin();it!=m.end();it++){
            ans+=it->first;
            if(it->second>1) ans+=to_string(it->second);
        }
        return ans;
    }

    map<string,int> f(const string& s,int i){
        map<string,int> ans;
        map<string,int> pre;
        string name;
        int cnt=0;
        bool hasPre=false;
        while(i<(int)s.size()&&s[i]!=')'){
            //是大写字母或左括号
            if((s[i]>='A'&&s[i]<='Z')||s[i]=='('){
                fill(ans,name,pre,hasPre,cnt);
                name.clear(); 
                //加进去之后这几个变量要清空一下，以便接收后边位置的情况
                hasPre=false;
                cnt=0;
                if(s[i]>='A'&&s[i]<='Z'){
                    name+=s[i++];
                }
                else{
                    pre=f(s,i+1);
                    hasPre=true;
                    i=where+1;
                }
            }
            else if(s[i]>='a'&&s[i]<='z'){
                name+=s[i++];
            }
            else{
                cnt=cnt*10+(s[i++]-'0');
            }
        }
        fill(ans,name,pre,hasPre,cnt); //最后也要加一下，不然会有遗漏
        where=i;
        return ans;
    }

    void fill(map<string,int>& ans,const string& name,const map<string,int>& pre,bool hasPre,int cnt){
        if(!name.empty()||hasPre){
            cnt=cnt==0?1:cnt;
            if(!name.empty()) ans[name]+=cnt;
            else{
                for(auto it=pre.begin();it!=pre.end();it++){
                    ans[it->first]+=(it->second)*cnt;
                }
            }
        }

    }
};
