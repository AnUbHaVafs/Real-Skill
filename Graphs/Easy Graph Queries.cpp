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
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

int n, m, q;
vector<vector<int>> g;

vector<int> vis;
vector<int> nodeCol;

// 1. TC = O(V + E)
// 2. Given G is a Explicit graph
// 3. Given G is a Sparse graph.
void dfs(int node, int color){
    // FUNCTION
    nodeCol[node] = color;
    vis[node] = 1;
    // END
    for(auto v: g[node]){
        if(!vis[v]){
            dfs(v, color);
        }
    }
}

void solve()
{
    cin>>n>>m>>q;
    g.resize(n+1);
    for(int i=0; i<m; i++){
        int a,b;
        cin>>a>>b;
        g[a].pb(b);
        g[b].pb(a);
    }
    vis.assign(n+1, 0);
    nodeCol.assign(n+1, 0);

    // component coloring // 1. {nodeCol, colNodes.} 2. nodeCol
    // since g is implicit, therefore no state
    int col = 0;
    for(int i=1; i<=n; i++){
        if(!vis[i]){
            col++;
            dfs(i, col);
        }
    }
    
    vector<vector<int>> colNodes(col+1);
    for(int i=1; i<=n; i++){
        colNodes[nodeCol[i]].pb(i);
    }
    // for(int i=1; i<=col; i++){
    //     cout<<i<<": ";
    //     for(auto v: colNodes[i]){
    //         cout<<v<<", ";
    //     }cout<<endl;
    // }
    for(int i=0; i<q; i++){
        int id;
        cin>>id;
        if(id==1){
            int x;
            cin>>x;
            cout<<colNodes[nodeCol[x]].size()<<endl;
        }
        else if(id==2){
            int x,y;
            cin>>x>>y;
            if(nodeCol[x]==nodeCol[y]){
                cout<<"YES"<<endl;
            }
            else{
                cout<<"NO"<<endl;
            }
        }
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