using ULL = unsigned long long;

class Solution {
public:
  static const int MAXN = 3001;
  TreeNode* nq[MAXN];
  ULL iq[MAXN]; //把编号类型改为unsigned long long,其他逻辑不变
  int l, r;

  int widthOfBinaryTree(TreeNode* root) {
      int ans = 1;
      l = r = 0;
      nq[r] = root;
      iq[r++] = 1ULL;
      while (l < r) {
          int size = r - l;
          ans = std::max(ans, (int)(iq[r - 1] - iq[l] + 1));
          for (int i = 0; i < size; i++) {
              TreeNode* node = nq[l];
              ULL id = iq[l++];
              if (node->left != nullptr) {
                  nq[r] = node->left;
                  iq[r++] = id * 2ULL;
              }
              if (node->right != nullptr) {
                  nq[r] = node->right;
                  iq[r++] = id * 2ULL + 1ULL;
              }
          }
      }
      return ans;
  }
};
//class Solution {
//public:
//    static const int MAXN=30001;
//    TreeNode* nq[MAXN];
//    long long iq[MAXN]; 
//    int l;
//    int r;
//
//    int widthOfBinaryTree(TreeNode* root) {
//        l=0;
//        r=0;
//        int ans=1; 
//        nq[r]=root;
//        iq[r++]=0; //每一层的起点编号都变成0
//        while(l<r){ 
//            int size=r-l;
//            ans=max(ans,(int)(iq[r-1]-iq[l]+1));
//            long long base=iq[l]; //记录每一层最左侧节点的编号
//            for(int i=0;i<size;i++){
//                TreeNode* cur=nq[l];
//                long long num=iq[l++]-base; //这一句实现每一层编号一定从0开始计，根本目的是防止下一层编号根据这一层递增。
//                if(cur->left!=nullptr){
//                    nq[r]=cur->left;
//                    iq[r++]=num*2; 
//                }
//                if(cur->right!=nullptr){
//                    nq[r]=cur->right;
//                    iq[r++]=num*2+1;
//                }
//            }
//        }
//        return ans;
//    }
//};

