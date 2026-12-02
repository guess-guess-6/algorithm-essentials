#include<bits/stdc++.h>
using namespace std;

class CircleDeque{
	private:
		static const int LIMIT=100;
		int cdeque[LIMIT];
		int l,r,size; 
	public:
		CircleDeque(){
			l=0;
			r=0;
			size=0;
		}
		
		bool is_empty(){
			return size==0;
		}
		
		bool is_full(){
			return size==LIMIT;
		}
		
		bool insertFront(int val){
			if(is_full()) return false;
			else{
				if(is_empty()){
					l=0;
					r=0;
					cdeque[0]=val;
				}
				else{
					l=l==0?(LIMIT-1):(l-1);
					cdeque[l]=val;
				}
				size++;
				return true;
			}
		}
		
		bool insertLast(int val){
			if(is_full()) return false;
			else{
				if(is_empty()){
					l=0;
					r=0;
					cdeque[0]=val;
				}
				else{
					r=r==LIMIT-1?0:r+1;
					cdeque[r]=val;
				}
				size++;
				return true;
			}
		}
		
		bool deletelast(){
			if(is_empty()) return false;
			else{
				r=r==0?(LIMIT-1):(r-1);
				size--;
				return true;
			}
		}
		
		bool deletefront(){
			if(is_empty()) return false;
			else{
				l=l==(LIMIT-1)?0:(l+1);
				size--;
				return true;
			}
		}
		
		int getfront(){
			if(is_empty()) return -1;
			return cdeque[l];
		}
		
		int getlast(){
			if(is_empty()) return -1;
			return cdeque[r];
		}
		
		int getsize(){
			return size;
		}
		

		
};

int main(){
	
	return 0;
} 
