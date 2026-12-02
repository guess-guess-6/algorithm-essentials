#include<bits/stdc++.h>
using namespace std;
int findmissing(int nums[],int n){
	int eorAll=0;
	int eorHas=0;
	for(int i=0;i<n;i++){
		eorAll^=i;
		eorHas^=nums[i];
	}
	eorAll^=n;
	return eorAll^eorHas;
}
int main(){

	return 0;
} 
