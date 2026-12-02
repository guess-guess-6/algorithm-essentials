#include<bits/stdc++.h> 
class Solution {
public:
    int reverseBits(int n) {
        uint32_t u=static_cast<uint32_t>(n);
        u=((u&0xaaaaaaaa)>>1)|((u&0x55555555)<<1);  //16进制写法(前边要加0x) a->1010 5->0101
        u=((u&0xcccccccc)>>2)|((u&0x33333333)<<2);  // c->1100 3->0011
        u=((u&0xf0f0f0f0)>>4)|((u&0x0f0f0f0f)<<4);  // f->1111 0->0000
        u=((u&0xff00ff00)>>8)|((u&0x00ff00ff)<<8); 
        u=(u>>16)|(u<<16);
        return u;
    }
};
