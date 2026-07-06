#include <iostream>
#include <vector>
#include <map>
using namespace std;

int main(){
    vector<int> arr = {5,2,5,4,5};
    map<int,int> freq;
    for(int i = 0; i < arr.size(); i++){
        freq[arr[i]]++;
    }
    int n = 0;
    cin>>n;
   
        if(freq.find(n) != freq.end()){
            cout<<"found";
        }
    
    return 0;
}