class Solution {
public:
    const long long MOD=1000000007;

    int nthMagicalNumber(int n, int a, int b) {
        long long lcm=lcmFn(a,b);
        long long ans=0;
        for(long long l=0,r=(long long)n*min(a,b),m=0;l<=r;){
            m=(l+r)/2;
            if(m/a+m/b-m/lcm>=n){
                ans=m;
                r=m-1;
            }
            else{
                l=m+1;
            }
        }
        return (int)(ans%MOD);
    }

    long long gcd(int a,int b){
        return (long long)b==0?a:gcd(b,a%b);
    }

    long long lcmFn(int a,int b){
        long long g=gcd(a,b);
        return (long long)a/g*b;
    }
};
