class Solution {
public:
    static const int MAXN=100001;
    long long heap[MAXN];
    int size1;

    void swap(int a,int b){
        long long temp=heap[a];
        heap[a]=heap[b];
        heap[b]=temp;
    }

    void heapify(int i){
        int l=i*2+1;
        while(l<size1){
            int best=l+1<size1&&heap[l+1]>heap[l]?l+1:l;
            best=heap[i]>heap[best]?i:best;
            if(best==i) break;
            swap(best,i);
            i=best;
            l=i*2+1;
        }
    }

    int halveArray(vector<int>& nums){
        long long sum=0;
        size1=nums.size();
        for(int i=size1-1;i>=0;i--){
            heap[i]=(long long)nums[i]<<20;
            sum+=heap[i];
            heapify(i);
        }
        sum/=2;
        long long num=0;
        int count=0;
        while(num<sum){
            heap[0]/=2;
            num+=heap[0];
            count++;
            heapify(0);
        }
        return count;
    }
};
