class Solution {
public:
    int where;
    string decodeString(string s) {
        where=0;
        return f(s,0);
    }

    string f(const string& s,int i){  //都别忘了i++
        string path;
        int cnt=0;
        while(i<(int)s.size()&&s[i]!=']'){
            if((s[i]>='a'&&s[i]<='z')||(s[i]>='A'&&s[i]<='Z')){
                path.push_back(s[i++]);
            }
            else if(s[i]>='0'&&s[i]<='9'){
                cnt=cnt*10+(s[i++]-'0');
            }
            else{
                path+=get(cnt,f(s,i+1));
                i=where+1;
                cnt=0;
            }
        }
        where=i;
        return path;
    }

    string get(int cnt,const string& str){
        string builder;
        for(int i=0;i<cnt;i++){
            builder+=str;
        }
        return builder;
    }
};
