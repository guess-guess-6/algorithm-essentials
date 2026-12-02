#include <iostream>
#include<climits>
#include<algorithm>
using namespace std;

const int MAXN=11;
static int kill[MAXN];
static int blood[MAXN];
int n;
int m;

void my_swap(int i,int j){
    int temp1=kill[i];
    kill[i]=kill[j];
    kill[j]=temp1;
    int temp2=blood[i];
    blood[i]=blood[j];
    blood[j]=temp2;
}

//n->一共几个技能 i->当前来到的时第几位置的个技能（从0开始） r->当前怪兽剩余的血量
int f(int n,int i,int r){
    //如果当前怪兽的血量<=0，说明前面0-(i-1)位置的技能已经把怪兽打败了，一共i个技能，返回当前的i就可以。
    if(r<=0) return i;
    //如果i来到n位置，且此时r>0，说明所有技能都放出后还是没有打败怪兽，这个方案无效返回INT_MAX。
    if(i==n) return INT_MAX;
    int ans=INT_MAX;
    //这里要用到我们之前学过的递归全排列的写法，不再详细地说了。
    for(int j=i;j<n;j++){
        my_swap(i,j);
        //每一层递归返回的ans都是前面0-(i-1)位置的技能已经确定之后，枚举i位置所有技能放法，在这些放法之下所有可行方案的最小值
        //ans会被一层一层地向上更新，最后得到的就是最少的技能数
        ans=min(ans,f(n,i+1,r-(r<=blood[i]?2*kill[i]:kill[i])));
        my_swap(i,j); //一定一定不能忘记换回去
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    while(cin>>t){
        for(int i=0;i<t;i++){
            cin>>n>>m;
            for(int j=0;j<n;j++){
                cin>>kill[j]>>blood[j];
            }
            int ans=f(n,0,m);
            cout<<(ans==INT_MAX?-1:ans)<<"\n";
        }
    }
    return 0;
}

