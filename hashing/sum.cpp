#include <iostream>
#include <vector>
#include <map>
using namespace std;

    typedef long long int ll;


    long long countStableSubarrays(vector<int>& a) {
        int n = a.size();

        vector<ll> p(n + 1, 0);
        for(int i = 0; i < n; i++) {
            p[i + 1] = p[i] + a[i];
        }

        map<pair<ll,ll>, ll> freq;

        ll count = 0;

        // add l = 0 initially
        freq[{a[0], p[1]}]++;

        for(int r = 1; r < n; r++) {

            // find valid l
            count += freq[{a[r], p[r] - a[r]}];

            // make r available as a future left index
            if(r + 1 < n)
                freq[{a[r], p[r + 1]}]++;
        }

        return count;
    }

int main(){
    vector<int>a = {9,3,3,3,9};
    
    cout<< countStableSubarrays(a)<<endl;
}