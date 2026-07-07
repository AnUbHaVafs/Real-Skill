#include <bits/stdc++.h>
using namespace std;

vector<int> kthRemainingInteger(vector<int>& nums, vector<vector<int>>& qq) {
    int n = nums.size();
    int q = qq.size();

    vector<int> ans(q);

    // pref[i] = count of even numbers in [0..i]
    vector<int> pref(n);
    for(int i=0; i<n; i++){
        if(nums[i]%2==0) pref[i] = 1;
    }
    for(int i=1; i<n; i++){
        pref[i] += pref[i-1];
    }

    // tmp[i] = next even value from index i (or -1 if none)
    vector<int> tmp(n);
    int ev = -1;
    for(int i=n-1; i>=0; i--){
        if(nums[i]%2==0) ev = nums[i];
        tmp[i] = ev;
    }

    int idx = 0;

    for(auto& x: qq){
        int l = x[0], r = x[1], k = x[2];

        // count of evens in [l..r]
        int cnt = pref[r];
        if(l>0) cnt -= pref[l-1];

        // no removal or all removed evens are > 2*k
        if(cnt==0 || tmp[l] > 2*k){
            ans[idx++] = 2*k;
            continue;
        }

        int lo = k, hi = k + cnt + 1;

        while(lo < hi){
            int mid = (lo + hi) / 2;

            // first index > 2*mid in [l..r]
            int pos = upper_bound(nums.begin()+l, nums.begin()+r+1, 2*mid) - nums.begin();

            int removed = 0;

            if(pos > l){
                int right = min(pos-1, r);
                removed = pref[right];
                if(l > 0) removed -= pref[l-1];
            }

            // remaining = mid - removed
            if(mid - removed >= k){
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        ans[idx++] = 2 * lo;
    }

    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    vector<int> arr;
    arr.resize(n);

    for (int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int q;
    cin >> q;
    vector<vector<int>> queries;
    queries.resize(q);
    for(int i=0;i<q;i++)
    {
        int l, r, k;
        cin >> l >> r >> k;
        queries[i] = {l,r,k};        
    }
    vector<int> res = kthRemainingInteger(arr, queries);
    for(auto v:res){
        cout<<v<<" ";
    }
    cout<<"\n";
    return 0;
}