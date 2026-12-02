#include<bits/stdc++.h>
using namespace std;

struct TreeNode{
		int val;
		TreeNode* left;
		TreeNode* right;
		TreeNode(int v): val(v),left(nullptr),right(nullptr) {}
};
		
		//先序遍历： 
void preOrder(TreeNode* head){
	if(head==nullptr) return;
	cout<<head->val<<" ";
	preOrder(head->left);
	preOrder(head->right);
}
		
		//中序遍历：
void inOrder(TreeNode* head){
	if(head==nullptr) return;
	inOrder(head->left);
	cout<<head->val<<" ";
	inOrder(head->right);
} 
		
		//后序遍历：
void posOrder(TreeNode* head){
	if(head==nullptr) return;
	posOrder(head->left);
	posOrder(head->right);
	cout<<head->val<<" ";
} 

int main(){
	TreeNode* head       = new TreeNode(1);
    head->left           = new TreeNode(2);
    head->right          = new TreeNode(3);
    head->left->left     = new TreeNode(4);
    head->left->right    = new TreeNode(5);
    head->right->left    = new TreeNode(6);
    head->right->right   = new TreeNode(7);
	
	cout<<"先序遍历："<<endl;
	preOrder(head);
	cout<<endl;
	cout<<"中序遍历："<<endl;
	inOrder(head);
	cout<<endl;
	cout<<"后序遍历："<<endl;
	posOrder(head); 
	cout<<endl;
	
	return 0;
}
