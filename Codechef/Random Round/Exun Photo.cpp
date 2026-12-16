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
#define el '\n'
#define two(X) (1<<(X))
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

struct node{
    vector<int> eles;
};

node merge(const node &a, const node &b){
    node ans;
    std::merge(ALL(a.eles), ALL(b.eles), back_inserter(ans.eles));
    return ans; 
}

int arr[200100];
node t[800100]; // voh joh node hai naa voh bss store hai ek arr mein.

// MERGE SORT TREE (TC=O(nlogn), SC=O(Nlogn))
void build(int id, int l, int r){
    if(l==r){
        //leaf node
        t[id].eles.clear();   // reuse across test cases
        t[id].eles.pb(arr[l]);
        return;
    }
    int mid = (l+r)/2;
    build(2*id,l,mid);
    build(2*id+1,mid+1,r);
    t[id] = merge(t[2*id],t[2*id+1]);
}

//  # of elements <=k in the range [lq..rq]
int query(int id, int l, int r,int lq, int rq, int k) {
    if(lq>r||l>rq){
        return 0;
    }
    if(lq<=l&&r<=rq){
        return upper_bound(ALL(t[id].eles), k)-t[id].eles.begin();
    }
    int mid = (l+r)/2;
    return query(2*id,l,mid,lq,rq,k) + query(2*id+1,mid+1,r,lq,rq,k);
}

void solve()
{
    int n,k;
    cin>>n>>k;
    for(int i=0; i<n; i++){
        cin>>arr[i];
    }

    build(1,0,n-1);
    ll total = 0;
    ll ans = 0;
    for(int i=1; i<n; i++){
        // c: elements which are smaller then curr one
        int c = query(1,0,n-1,0,i-1,arr[i]-1);
        total += c;
        if(k>1){
            ans += (c + k - 2) / (k - 1); // min shift kitne chahiye left mein for window of size k
        }
    }
    if(k==1){
        if(total==0)cout<<0<<el; // either desc or not
        else cout<<-1<<el;
        return;
    }
    cout<<ans<<el;
}

int main()
{
    IOS
    int tt = 1;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}