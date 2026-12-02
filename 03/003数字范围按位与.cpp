class Solution {
public:
    int rangeBitwiseAnd(int left, int right) {
        if(right==left) return right;
        while(right>left){
            right-=(right&-right); //取此时right最右侧的1
        }
        return right;
    }
};
