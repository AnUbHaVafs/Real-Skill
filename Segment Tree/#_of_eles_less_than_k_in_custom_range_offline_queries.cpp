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
#define pr(arr, n) \
    for(int i = 0; i < n; i++) cout << arr[i] << " "; \
    cout << endl;

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

const int MAXN = 100100;
int arr[MAXN];
int t[4*MAXN];

void build(int id, int l, int r){
    if(l==r){
        t[id] = 0;
        return;
    }
    int mid = (l+r)>>1;
    build(id<<1,l,mid);
    build(id<<1|1,mid+1,r);
    t[id] = t[id<<1] + t[id<<1|1];
}
void update(int id, int l, int r, int pos, int val){
    if(pos<l||pos>r)return;
    if(l==r){
        t[id] = val;
        return;
    }
    int mid = (l+r)>>1;
    update(id<<1,l,mid,pos,val);
    update(id<<1|1,mid+1,r,pos,val);
    t[id] = t[id<<1] + t[id<<1|1];
}
int query(int id, int l, int r, int lq, int rq){
    if(lq>r||l>rq)return 0;
    if(lq<=l&&r<=rq){
        return t[id];
    }
    int mid = (l+r)>>1;
    return query(id<<1,l,mid,lq,rq) + query(id<<1|1,mid+1,r,lq,rq);
}

void solve()
{
    int n;
    cin>>n;
    vector<pii> nums;
    for(int i=0; i<n; i++){
        cin>>arr[i];
        nums.pb({arr[i],i});
    }
    // O(NlogN)
    sort(ALL(nums));
    // Offline queries
    int q;
    cin>>q;
    vector<pair<pii,pii>> queries;
    for(int i=0; i<q; i++){
        int l,r,k;
        cin>>l>>r>>k;
        l--,r--;
        queries.pb({{k,i},{l,r}});
    }
    // O(QlogQ)
    sort(ALL(queries));
    build(1,0,n-1);
    int res [q];
    int pos = 0;
    for(int i=0; i<q; i++){
        while(pos<nums.size() && nums[pos].f<=queries[i].f.f){
            update(1,0,n-1,nums[pos].s,1); // toggle all 0s -> 1
            pos++;
        }
        int ans = query(1,0,n-1,queries[i].s.f,queries[i].s.s);
        // cout<<ans<<endl;
        res[queries[i].f.s] = ans;
    }
    for(int i=0; i<q; i++){
        cout<<res[i]<<" ";
    }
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