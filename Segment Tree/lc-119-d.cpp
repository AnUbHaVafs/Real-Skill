#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define ALL(x) (x).begin(), (x).end()
#define psi pair<string, int>
#define pb push_back
#define f first
#define s second
#define mp(x, y) make_pair(x, y)
#define two(X) (1<<(X))
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};

struct node{
    vector<ll> eles;   // changed int -> ll (prefix sums overflow int)
};

node merge(const node &a, const node &b){
    node ans;
    std::merge(ALL(a.eles), ALL(b.eles), back_inserter(ans.eles));
    return ans;
}

ll arr[100100];        // changed int -> ll: this now holds prefix sums, not raw nums
node t[400100];

// MERGE SORT TREE (TC=O(nlogn), SC=O(nlogn))
void build(int id, int l, int r){
    if(l==r){
        t[id].eles.pb(arr[l]);
        return;
    }
    int mid = (l+r)/2;
    build(2*id,l,mid);
    build(2*id+1,mid+1,r);
    t[id] = merge(t[2*id],t[2*id+1]);
}

//  # of elements >k in the range [lq..rq]
ll query(int id, int l, int r,int lq, int rq, ll k) {   // k changed int -> ll
    if(lq>r||l>rq){
        return 0;
    }
    if(lq<=l&&r<=rq){
        return t[id].eles.end() - upper_bound(ALL(t[id].eles), k);
    }
    int mid = (l+r)/2;
    return query(2*id,l,mid,lq,rq,k) + query(2*id+1,mid+1,r,lq,rq,k);
}

class Solution {
public:
    ll distantSubarrays(vector<int>& nums, int goal, int k) {
        int n = nums.size();

        // build prefix sums into the SAME global arr[], indices 0..n (n+1 values)
        arr[0] = 0;
        for(int i=0; i<n; i++){
            arr[i+1] = arr[i] + nums[i];
        }

        build(1, 0, n);   // tree now spans positions 0..n of arr[]

        ll totalSubarrays = (ll)n * (n + 1) / 2;
        ll closeCount = 0;

        for(int j=0; j<n; j++){
            ll endSum = arr[j+1];
            ll lowerBound = endSum - goal - k;
            ll upperBound = endSum - goal + k;

            ll countGreaterThanLower   = query(1, 0, n, 0, j, lowerBound);
            ll countGreaterOrEqualUpper = query(1, 0, n, 0, j, upperBound - 1);

            closeCount += countGreaterThanLower - countGreaterOrEqualUpper;
        }

        return totalSubarrays - closeCount;
    }
};