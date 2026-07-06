#include <iostream>
#include<vector>
#include<algorithm>
typedef long long int ll ;
using namespace std;

int diff(vector<int>&a){
int n = a.size();
int turnA = 0,turnB= 0,curr=0;
if(a[0]%2 == 0){
    turnA+=a[0];
    reverse(a.begin()+1,a.end());
}
for(int i= 1 ; i< n ; i++){
    curr = a[i];
     
    cout<<"c :"<<curr<<endl;
 if(i%2 == 0){
    turnA+=curr;
    cout<<"A1 : " <<turnA<<endl;
 }else{
    turnB+=curr;
    
    cout<<"B1 : " <<turnB<<endl;
 }
  if(curr%2 == 0){
    reverse(a.begin()+i,a.end());
    
  }
 
  
}
cout<<"A:"<<turnA<<endl;
cout<<"B:"<<turnB<<endl;
return abs(turnA-turnB);
}
int main(){
    vector<int>a {3,6,5,3,2};
    cout<<"ans: "<<diff(a)<<endl;
}