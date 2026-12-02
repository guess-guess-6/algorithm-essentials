class Solution {
private:
    static const int MIN=INT_MIN;
public:
    int divide(int dividend, int divisor) { //根据题意分类讨论
        if(dividend==MIN&&divisor==MIN){  //dividened->a  divisor->b
            return 1;
        }
        if(dividend!=MIN&&divisor!=MIN){
            return div(dividend,divisor);
        }
        if(divisor==MIN){ //a!=MIN,一个数除以一个绝对值很大的负数->0
            return 0;
        }
        if(divisor==neg(1)){ //a==MIN
            return INT_MAX;  //题目要求的
        }
        //若a==MIN,b既不是MIN，也不是-1
        dividend=add(dividend,divisor>0?divisor:neg(divisor)); //给a加上b的绝对值，让它没那么小
        int ans=div(dividend,divisor); //然后求没那么小的a和b的商
        int offset=divisor>0?neg(1):1;
        //如果b一开始是负的，最后的商比真实的要小，得+1才更接近真实商
        //如果b一开始是正的，最后的商是个负数，绝对值比真实商的绝对值小，要减1，才更接近真实商
        return add(ans,offset);
    }

    int add(int a,int b){
        int ans=a;
        while(b!=0){
            ans=a^b; //两数异或得到的结果可以看作两数无进位相加的结果
            b=(a&b)<<1; //(a&b)<<1是a和b相加的进位信息
            //只要此时的进位信息(b)!=0就继续循环
            //如果某次进位相加的结果==0，证明最终结果可以用上一步无无进位相加的结果来表示了
            a=ans;
            //while循环的过程其实就是不断复用 无进位相加结果+进位信息 的过程
        }
        return ans;
    }

    int minus(int a,int b){ //a-b 就等于 a+(-b),先得到b的相反数，再用add加起来
        return add(a,neg(b));
    }

    int neg(int n){
        return add(~n,1); //n的相反数=~n+1 此处“+”用add代替
    }
    //这个函数该题用不到，提交的时候要去掉或者注释掉
    // int multiply(int a,int b){ //这个实现可以自己写一下两个二进制竖乘的形式来理解
    //     int ans=0;
    //     while(b!=0){
    //         if((b&1)!=0){ //如果b此时的最右侧一位不为0
    //             ans=add(ans,a); //就把a此时移位后的状态加进去
    //         }
    //         a=a<<1;
    //         b=(b>>1)&(minus((1<<31),1)); //b无符号右移1位
    //         //b无符号右移i位=b有符号右移i位（此时最高位上都是补的1）& 一个二进制形式x
    //         //x为 低位（共32-i位都是1），高位（共i位都是0） 这样按位与之后就可以把右移时高位补的1刷为0
    //         //x怎么得到：(1<<(32-i))-1
    //         //b必须是无符号右移，这样无论a是正是负都能算对，计算机自己也可以溢出出正确答案。
    //     }
    //     return ans;
    // }

    int div(int a,int b){ //这个函数只能用于a，b均不是最小整数的情况
        int x=a<0?neg(a):a; //a转为大于等于0的形式
        int y=b<0?neg(b):b; //b同理
        int ans=0;
        for(int i=30;i>=0;i=minus(i,1)){ //不能用减号
            //最高位是符号位，一定为0，不做处理
            if((x>>i)>=y){  //因为是向下取整，我们从2的30次方开始，看x是否大于等于y*2的i次方，如果真的大于等于说明商的二进制形式的第i位有1，又因为担心(y<<i)会溢出（此处因为默认是非负数，溢出会出错），改为(x<<i)
                ans|=(1<<i);
                x=minus(x,y<<i);  //x减去y*2的i次方，再继续判断更低位
            }
        }
        return (a<0)^(b<0)?neg(ans):ans;
        //最后看a，b的符号，符号相同取正，不同取负
    }
};
