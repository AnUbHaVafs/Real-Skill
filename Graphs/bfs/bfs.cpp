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

vector<int> vis, dis;
void bfs(int sc_node){
    queue<int> q;

    dis[sc_node] = 0;
    vis[sc_node] = 1;
    q.push(sc_node);

    while(!q.empty()){
        int node = q.front();
        q.pop();
        for(auto v: g[node]){
            if(!vis[v]){
                dis[v] = dis[node] + 1;
                vis[v] = 1;
                q.push(v);
            }
        }
    }
}

void solve()
{
    cin>>n>>m;
    g.resize(n+1);
    for(int i=0; i<m; i++){
        int a,b;
        cin>>a>>b;
        g[a].pb(b); // dir G
    }
    vis.assign(n+1, 0);
    dis.assign(n+1, INF);

    bfs(1);

    for(int i=1; i<=n; i++){
        cout<<i<<": "<<vis[i]<<", "<<dis[i]<<endl;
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