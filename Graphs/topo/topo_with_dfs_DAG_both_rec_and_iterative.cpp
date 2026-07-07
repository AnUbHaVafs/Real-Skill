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
#define two(X) (1 << (X))
#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);
const int MOD = 1e9 + 7;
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

vector<vector<int>> g;
vector<int> vis;
int n, m;
vector<int> topo, dp;

void dfs_topo(int node)
{
    vis[node] = 1;
    for (auto v : g[node])
    {
        if (!vis[v])
        {
            dfs_topo(v);
        }
    }
    topo.push_back(node);
}

int rec(int node){ // reutnr the longest path till this node.
    if(dp[node]!=-1)return dp[node];
    int ans = 1;
    for(auto v:g[node]){
        // DAG
        ans = max(ans, 1 + rec(v));
    }
    return dp[node]=ans;
}

int main()
{
    cin >> n >> m;
    g.resize(n + 1);
    vis.assign(n + 1, 0);
    dp.assign(n + 1, -1);

    for (int i = 0; i < m; i++){
        int a, b; cin >> a >> b;
        g[a].pb(b);
    }

    for (int i = 1; i <= n; i++){
        if (!vis[i]){
            dfs_topo(i);
        }
    }
    reverse(topo.begin(), topo.end());
    for (int i = 0; i < topo.size(); i++){
        cout << topo[i] << " ";
    }
    cout<<endl;

    // To find lngest Path in DAG
    // 1. Recursive way (Topo dfs not needed only rec() will do)
    // int ans = 0;
    // for(int i=1; i<=n; i++){
    //     ans = max(ans, rec(i));
    // }
    // cout<<ans<<endl; // longest path

    // 2. Iterative way (Need dfs topo + iteration on returned topo without reverse)
    // int ans2 = 1;
    // for(auto v: topo){
    //     dp[v] = 1;
    //     for(auto neigh: g[v]){
    //         dp[v] = max(dp[v], 1 + dp[neigh]); // Just like LIS(form 2) dp[v] is calc using smaller state dp[neigh]
    //     }
    //     ans2 = max(ans2, dp[v]);
    // }
    // cout<<ans2<<endl;
    
}