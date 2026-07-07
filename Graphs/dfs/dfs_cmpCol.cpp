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
vector<int> nodeCol;

void dfs(int node, int color){
    // FUNCTION
    nodeCol[node] = color;
    // END
    vis[node]=1;
    for(auto v:g[node]){
        if(!vis[v]){
            dfs(v, color);
        }
    }
}

void solve()
{
    cin>>n>>m;
    g.resize(n+1);
    vis.resize(n+1);
    nodeCol.resize(n+1);
    for(int i=0; i<m; i++){
        int a,b;
        cin>>a>>b;
        g[a].eb(b);
        g[b].eb(a);
    }

    int color = 0; 
    for(int i=1; i<=n; i++){
        if(!vis[i]){
            color++;
            dfs(i, color);
        }
    }

    // 1. color -> no. of components
    cout<<color<<endl;

    // 2. This node has this nodeCol[i]
    for(int i=1; i<=n; i++){
        cout<<i<<": "<<nodeCol[i]<<endl;
    }
    cout<<endl;

    // 3. colNodes[i] -> Nodes that has color i.
    // == which nodes are in the components.
    vector<int> colNodes[color+1];
    for(int i=1; i<=n; i++){
        colNodes[nodeCol[i]].pb(i);
    }
    for(int i=1; i<=color; i++){
        cout<<i<<" : [ ";
        for(auto v:colNodes[i]){
            cout<<v<<", ";
        }
        cout<<"]"<<endl;
    }
    cout<<endl;

    // 4. all component sizes
    vector<int> compSizes;
    for(int i=1; i<=color; i++){
        compSizes.pb(colNodes[i].size());
    }

    for(auto v:compSizes){
        cout<<v<<" ";
    }
    cout<<endl;

    // 5. num of edges (u,v) that decrease the num of conn. cmps.
    long long ans = 0;
    for(auto v:compSizes){
        ans += 1LL*v*(n-v);
    }
    ans /= 2;
    cout<<ans<<endl;

    // 6. queries if the nodes are in same component or not;
    int q;
    cin>>q;
    while(q--){
        int x,y;
        cin>>x>>y;
        if(nodeCol[x]==nodeCol[y]){
            cout<<"Yes"<<endl;
        }
        else{
            cout<<"No"<<endl;
        }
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