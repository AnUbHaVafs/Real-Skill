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
vector<int> vis; // represents cols
bool isBipartite = true;

void dfs(int node, int color){
    // FUNCTION
    vis[node] = color;
    // END
    for(auto v:g[node]){
        if(!vis[v]){
            dfs(v, 3-color);
        }
        else if(vis[v]==vis[node]){
            isBipartite = false;
        }
    }
}

void solve()
{
    cin>>n>>m;
    g.resize(n+1);
    vis.assign(n+1, 0);
    for(int i=0; i<m; i++){
        int a,b;
        cin>>a>>b;
        g[a].eb(b);
        g[b].eb(a);
    }

    for(int i=1; i<=n; i++){
        if(!vis[i]){
            dfs(i, 1);
        }
    }

    cout<<isBipartite<<endl;
    for(int i=1; i<=n; i++){
        cout<<i<<" "<<vis[i]<<" ";
    }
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