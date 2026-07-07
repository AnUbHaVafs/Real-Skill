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
#define printArr(arr, n)        \
    do {                        \
        for(int i = 0; i < n; i++) \
            cout << arr[i] << " "; \
        cout << endl;           \
    } while(0)

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

int n,D,arr[100100];
map<ll,ll> compVal;
int t[400400];

// re-max : what is the max len subsq found end at value val till yet
void update(int id, int l, int r, int pos, int val){
    if(pos<l||pos>r)return;
    if(l==r){
        t[id] = max(t[id],val);
        return;
    }
    int mid = (l+r)>>1;
    update(id<<1,l,mid,pos,val);
    update(id<<1|1,mid+1,r,pos,val);
    t[id] = max(t[id<<1], t[id<<1|1]);
}

// search max (len) in the range of [currEndingVal - D, currEndingVal + D]
int query(int id, int l, int r, int lq, int rq){
    if(lq>r||l>rq)return 0;
    if(lq<=l&&r<=rq){
        return t[id];
    };
    int mid = (l+r)>>1;
    return max(query(id<<1,l,mid,lq,rq), query(id<<1|1,mid+1,r,lq,rq));
}

void solve()
{
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>arr[i];
        compVal[arr[i]];
    }
    cin>>D;
    int cnt = 0;
    for(auto &v:compVal){
        v.second = cnt++; // coordinate_compression
    }
    int dp[n];
    int ans = 0;
    for(int i=0;i<n;i++){
        int lo = arr[i] - D;
        int hi = arr[i] + D;
        // now find their compressed Values and ranges;
        auto it = compVal.upper_bound(hi);
        it--; hi=it->second;

        it = compVal.lower_bound(lo);
        lo = it->second;

        // there are no check for lower and higher bound bc at worst case it will fall back to this arr[i] which will always exists
        dp[i] = query(1,0,cnt-1,lo,hi)+1; //worst case: 0+1
        ans = max(ans, dp[i]);
        update(1,0,cnt-1,compVal[arr[i]],dp[i]);
    }   
    cout<<ans<<endl;
}

int main()
{
    IOS
    int tt = 1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}