class Solution {
public:
    int superpalindromesInRange(string left, string right) {
        long long l=stoll(left);
        long long r=stoll(right);
        long long limit=static_cast<long long>(sqrt(r));
        //等号后边相当于 (long long)sqrt(r) 但更推荐用上边的写法。
        long long seed=1; //种子
        long long num=l; //放回文数
        int ans=0; //计数
        do{
            num=evenEnlarge(seed); //偶数长度回文数
            //回文数要在limit内，check是见检查num^2是否在[l,r]内且为回文数。
            if(num<=limit&&check(num*num,l,r)){
                ans++;
            }
            num=oddEnlarge(seed);
            if(num<=limit&&check(num*num,l,r)){
                ans++;
            }
            seed++;
        }while(num<limit); //num最后是奇数长度的回文数，按它来判断什么时候结束循环不会漏掉答案
        //另外关于为什么不是num<=limit,一是本身==的情况就几乎不可能，二是在do中已经有num<=limit了，即使有也不会漏掉，这里写严格<更保守一点。
        return ans;
    }

private:
    long long evenEnlarge(int seed){
        long long ans=seed;
        while(seed!=0){
            ans=ans*10+seed%10;
            seed/=10;
        }
        return ans;
    }

    long long oddEnlarge(int seed){
        long long ans=seed;
        seed=seed/10;
        while(seed!=0){
            ans=ans*10+seed%10;
            seed/=10;
        }
        return ans;
    }

    bool check(long long ans,long long l,long long r){
        return ans>=l&&ans<=r&&isPalindrome(ans);
    }

    //之前我们判断是否为回文数是在字符串的基础上，一位一位地核对是否一致
    //这里我们不把数字转为字符串，而是直接判断头尾每一位数字是否相等。
    bool isPalindrome(long long num){
        long long offset=1;
        //首先把offset变成和num位数一样的10^n。
        while(num/offset>=10){
            offset*=10;
        }
        //可能我们先想到的是这个写法:
        // while(offset<=num){
        //     offset*=10;
        // }
        // offset/=10;
        //但是这个写法offset肯定会大于num才能出while，如果num很大，offset可能溢出，但是我们使用的这个写法就没有溢出风险。
        while(num!=0){
            // num/pffset->此时num的最高位 num%10->此时num的最低位。
            if(num/offset!=num%10){
                return false; // 一旦发现有不一样的就直接返回false
            }
            num=(num%offset)/10; // 把num的头尾都去掉
            offset/=100; //offset还是变成和num一样位数的10^n。 
        }
        return true;
    }
};
