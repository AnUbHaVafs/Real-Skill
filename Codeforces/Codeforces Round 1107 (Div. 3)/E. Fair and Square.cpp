#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define ALL(x) (x).begin(), (x).end()
#define psi pair<string, int>
#define pb push_back
#define eb emplace_back
#define f first
#define s second
#define two(X) (1<<(X))
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

int n,m;
vector<vector<int>> g;
vector<int> vis;
vector<ll> sz;
ll ans = 0;

// notes: dfs code: level choice check and move
void dfs(int node){
    // FUNCTION
    vis[node]=1;
    sz[node] = 1;
    // END
    for(auto v:g[node]){
        if(!vis[v]){
            dfs(v);
            sz[node] += sz[v];
        }
    }
    cout<<node<<endl;
    // if(sz[node]!=1 && sz[node]!=n){
    //     ans += sz[node] * (1ll * n - 1 - sz[node]);
    //     cout << node << " " << sz[node] * (1ll * n - 1 - sz[node]) << " " << sz[node] << " " << (1ll * n - 1 - sz[node])<<endl;
    // }
}

void solve()
{
    g.clear(); vis.clear(); sz.clear();
    cin>>n;
    g.resize(n); vis.assign(n,0); sz.assign(n,0);
    ans = 0;

    int a[n];
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    for(int i=0; i<n-1; i++){
        int a,b;
        cin>>a>>b;
        a--;b--;
        g[a].eb(b);
        g[b].eb(a);
    }
    dfs(0);
    cout<<ans<<endl;
}

int main()
{
    IOS
    int tt;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}