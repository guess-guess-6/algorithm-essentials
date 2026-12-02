#include<bits/stdc++.h>
using namespace std;

struct TreeNode{
	int val;
	TreeNode* left;
	TreeNode* right;
	TreeNode(int v):val(v),left(nullptr),right(nullptr){}
};

//先序遍历： 
void preOrder(TreeNode* head){
	if(head!=nullptr){
		stack<TreeNode*> s;
		s.push(head);
			while(!s.empty()){
				head=s.top();
				cout<<head->val<<" ";
				s.pop();
				if(head->right!=nullptr){
					s.push(head->right);
				}
				if(head->left!=nullptr){
					s.push(head->left);
				}
			}
		}
}

//中序遍历： 
void inOrder(TreeNode* head){
	if(head!=nullptr){
		stack<TreeNode*> s;
		while(head!=nullptr||!s.empty()){
			if(head!=nullptr){
				s.push(head);
				head=head->left;
			}
			else{
				head=s.top();
				cout<<s.top()->val<<" ";
				head=head->right;
				s.pop();
			}
		}
	}
} 

//后序遍历： 
//法一：
void posOrder_twostacks(TreeNode* head){
	if(head!=nullptr){
		stack<TreeNode*> s;
		stack<TreeNode*> help;
		s.push(head);
		while(!s.empty()){
			head=s.top();
			help.push(head);
			s.pop();
			if(head->left!=nullptr){
				s.push(head->left);
			}
			if(head->right!=nullptr){
				s.push(head->right);
			}
		}
		while(!help.empty()){
			cout<<help.top()->val<<" ";
			help.pop();
		}
	}
} 

//法二：
void posOrder_onestack(TreeNode* head){
	if(head!=nullptr){
		stack<TreeNode*> s;
		s.push(head);
		while(!s.empty()){
			TreeNode* cur=s.top();
	    	if(cur->left!=nullptr&&head!=cur->left&&head!=cur->right){
				s.push(cur->left);
			}
			else if(cur->right!=nullptr&&head!=cur->right){
				s.push(cur->right);
			}
			else{
				head=s.top();
				cout<<head->val<<" ";
				s.pop();
			}
		}
	}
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
	posOrder_twostacks(head); 
	cout<<endl;
	posOrder_onestack(head); 
	cout<<endl;
	
	return 0;
} 
