/**typedef int ll; 
class Solution {
public:
    int search(vector<int>& a,int target) {
        int n = a.size();
        if(n==1){
            if(a[0]==target){
                return 0;
            }
            return -1;
        }
        if(n==2){
            if(a[0]==target){
                return 0;
            }
            if(a[1]==target){
                return 1;
            }
            return -1;
        }
        ll low = 0 ; ll high = n-1;
        ll valley = -1; 
        ll l1 = -1;ll r1=-1;ll l2 = -1;ll r2 = -1;
        if(a[low]<=a[high]){
            l1 = low ; r1 = high; 
        }else{
            while(low<=high){
                ll mid = (low + high)/2; 
                //cout<<mid<<"\n";
                if(mid-1>=0 && a[mid-1]>a[mid]){
                    valley = mid; 
                    break; 
                }else{
                    if(mid+1<=n-1 && a[mid]>a[mid+1]){
                        valley = mid + 1;
                        break;
                    }else{
                        if(a[mid]<=a[n-1]){
                            high = mid - 1;
                        }else{
                            low = mid + 1;
                        }
                    }

                }

            }
            l1 = 0 ; 
            r1 = valley - 1; 
            l2 = valley;
            r2 = n-1;
            cout<<valley<<endl;
            //cout<<l1<<" "<<r1<<" "<<l2<<" "<<r2<<"\n";
        }


        ll l,r ; 
        if(l1!=-1 && r1!=-1){
            if(target>=a[l1] && target<=a[r1]){
                l = l1;r = r1;
            }
        }

        if(l2!=-1 && r2!=-1){
            if(target>=a[l2] && target<=a[r2]){
                l = l2;r = r2;
            }
        }

        if(l==-1){
            return -1;
        }

        while(l<=r){
            ll mid = (l+r)/2; 
            if(a[mid]==target){
                return mid; 
            }else if(a[mid]>target){
                r = mid - 1;
            }else{
                l = mid + 1;
            }
        }


        return -1;
    }
};**/