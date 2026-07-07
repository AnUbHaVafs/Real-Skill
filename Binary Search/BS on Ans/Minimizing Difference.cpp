#include<bits/stdc++.h>
using namespace std;

using ll = long long;

ll n,k;
vector<ll> arr;

bool check(ll X){
    ll diff_to_make = 0;
    for(int i=0;i<n/2;i++){
        ll curr_diff = arr[n-i-1]-arr[i];
        diff_to_make += max(0ll, curr_diff-X);
    }
    return diff_to_make<=k;
}

void solve(){
    cin>>n>>k;
    arr.resize(n);
    ll lo=0, hi=-1, ans=0;
    for(int i=0;i<n;i++){
        cin>>arr[i];
        hi = max(hi, arr[i]);
    }
    
    sort(arr.begin(), arr.end());
    
    while(lo<=hi){
        ll mid = (lo + (hi-lo)/2);
        if(check(mid)){
            ans = mid;
            hi = mid-1;
        }
        else lo = mid+1;
    }
    cout<<ans<<endl;
}

int main(){
    solve();
    return 0;
}