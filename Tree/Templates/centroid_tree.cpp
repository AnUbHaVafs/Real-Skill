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

int N;
vector<vector<int>> g;

int dep[200100];
int par[200100];
int subtreeSz[200100];

void dfs(int node, int parent, int depth){
    par[node] = parent;
    dep[node] = depth;
    subtreeSz[node] = 1;

    for(auto v: g[node]){
        if(v!=parent){
            dfs(v, node, depth+1);
            subtreeSz[node] += subtreeSz[v];
        }
    }
}

int centroid = INF;

void dfs2(int node){
    bool found = true;

    for(auto v: g[node]){
        if(v!=par[node]){
            if(subtreeSz[v]>(N/2)){
                dfs2(v);
                found = false;
            }
        }        
    }
    if(found){
        centroid = node;
    }
}

void solve()
{
    cin>>N;
    g.clear();

    g.assign(N+1, vector<int>());
    for(int i=1; i<N; i++){
        int a,b;
        cin>>a>>b;
        g[a].pb(b);
        g[b].pb(a);
    }

    // find subtreeSz as pre-computation
    dfs(1,0,0);

    // start from random node and go to direction of child having weigh/subtreesz > N/2
    // if not (node --> centroid)
    dfs2(1);
    cout<<centroid<<endl;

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