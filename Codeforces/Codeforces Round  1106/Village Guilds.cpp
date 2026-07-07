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
const int maxN = 2e5+1;
vector<int> g[maxN];

int dep[maxN];  // == dis
int dp[maxN];
int ans[maxN];

// int par[maxN];
// bool isLeaf[maxN];
// int SubtreeSz[maxN];
// int numChild[maxN];
// printPath can also be done
// Diameter == given nodes (u,v), longest Path = Diameter of a Tree

void dfs(int node, int parent=-1){
    // keep things here just like node is leaf node
    ans[node] = 0;
    dp[node] = dep[node];
    int m1 = dep[node], m2 = dep[node];
    for(auto v: g[node]){
        if(v!=parent){
            dep[v]=dep[node]+1;
            dfs(v, node);
            ans[node] += ans[v];
            dp[node] = max(dp[node], dp[v]);
            if(dp[v]>=m1){
                m2 = m1;
                m1 = dp[v];
            }
            else if(dp[v]>=m2){
                m2 = dp[v];
            }
        }
    }
    ans[node] += m2-dep[node]+1;
}

void solve()
{
    cin>>N;
    for(int i=1; i<N; i++){ // this loop is just for N-1 iterations
        int p; cin>>p;
        g[p-1].pb(i);
    }
    dfs(0);
    cout<<ans[0]<<endl;
    for(int i=0;i<N;i++){
        g[i].clear();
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