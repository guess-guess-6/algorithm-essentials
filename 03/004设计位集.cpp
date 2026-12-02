class Bitset {
private:
    vector<uint32_t> set;
    int size1;
    int zeros;
    int ones;
    bool reverse;  //记忆现在是否处于翻转后的状态->0代表存在，1代表不存在
public:
    Bitset(int size) {
        set.resize((size+31)/32,0);
        size1=size;
        zeros=size; //记忆的是不存在的个数
        ones=0;  //记忆的是存在的个数
        reverse=false;
    }
    
    void fix(int idx) {
        int index=idx/32;
        int bit=idx%32;
        if(!reverse){
            if((set[index]&((uint32_t)1<<bit))==0){
                zeros--;
                ones++;
                set[index]|=(uint32_t)1<<bit;
            }
        }
        else{
            if((set[index]&(uint32_t)1<<bit)!=0){
                zeros--;
                ones++;
                set[index]^=(uint32_t)1<<bit;
            }
        }
    }
    
    void unfix(int idx) {
        int index=idx/32;
        int bit=idx%32;
        if(!reverse){
            if((set[index]&((uint32_t)1<<bit))!=0){
                ones--;
                zeros++;
                set[index]^=(uint32_t)1<<bit;
            }
        }
        else{
            if((set[index]&((uint32_t)1<<bit))==0){
                ones--;
                zeros++;
                set[index]|=(uint32_t)1<<bit;
            }
        }
    }
    
    void flip() {
        reverse=!reverse;
        int temp=zeros;
        zeros=ones;
        ones=temp;
    }
    
    bool all() {
        return ones==size1;
    }
    
    bool one() {
        return ones>0;
    }
    
    int count() {
        return ones;   
    }
    
    string toString() {
        string builder;
        builder.reserve(size1); //预分配给builder了size1的容量，但是builder.size()仍旧为0，这样后边push_back()的时候不用扩容，更快速。
        for(int i=0,k=0;i<size1;k++){ //k代表set的下标，i是用bit存数的下标
            uint32_t number=set[k];
            for(int j=0;j<32&&i<size1;j++,i++){
                int status=(number>>j)&1;//看这一位的状态是0还是1
                status^=reverse?1:0;//如果reverse了，1变0，0变1
                builder.push_back(status?'1':'0');
            }

        }
        return builder;
    }
};

/**
 * Your Bitset object will be instantiated and called as such:
 * Bitset* obj = new Bitset(size);
 * obj->fix(idx);
 * obj->unfix(idx);
 * obj->flip();
 * bool param_4 = obj->all();
 * bool param_5 = obj->one();
 * int param_6 = obj->count();
 * string param_7 = obj->toString();
 */
