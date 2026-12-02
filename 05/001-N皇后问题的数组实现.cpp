class Solution {
public:
    int totalNQueens(int n) {
        if(n<1) return 0;
        vector<int> path(n,0);
        return f(0,path,n);
    }

    //i是代表当前要处理哪一行的皇后了，同时也代表0...i-1行的皇后都处理好了，没有冲突的，0...i-1行皇后的位置都存在path里
    //n代表是n皇后问题
    //f返回的是前边0...i-1行皇后确定的情况下，后边从i到n-1行皇后放置的方法数。
    int f(int i,vector<int>& path,int n){
        //i==n时代表前边0...n-1行的皇后都放好了且没有冲突，也就是找到了一种方法，返回1。
        if(i==n) return 1;
        int ans=0;
        //把第i行的皇后放到每一列的情况都尝试一次
        for(int j=0;j<n;j++){
            //如果在第i行第j列放一个皇后和之前0...i-1行的皇后都不冲突，就把第i行这个皇后加到path里，此时0...i行的皇后都处理完了，对i+1行再调递归。
            if(check(path,i,j)){
                path[i]=j;
                ans+=f(i+1,path,n);
            }
        }
        return ans;
    }

    //检查在第i行第j列放皇后会不会和0...i-1行的任何一个皇后冲突，0...i-1行皇后的信息都存在path里。
    bool check(const vector<int>& path,int i,int j){
        //遍历0...i-1行的皇后
        for(int k=0;k<i;k++){
            //检查：皇后不能在同一列;两个行数下标相减的绝对值不能等于两个列数下标相减的绝对值->两个皇后连线的斜率的绝对值不能==1->两个皇后不在同一对角线上。
            if(j==path[k]||abs(i-k)==abs(j-path[k])){
                return false;
            }
        }
        return true;
    }
};
