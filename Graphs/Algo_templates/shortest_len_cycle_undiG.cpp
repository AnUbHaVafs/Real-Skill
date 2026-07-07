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

int N,M;
vector<vector<int>> g;
vector<int> dis;
int shortestLen = INF;

void bfs(int st_node){
    queue<int> q;
    q.push(st_node);
    dis[st_node] = 0;
    while(!q.empty()){
        int node = q.front();
        q.pop();
        for(auto v:g[node]){
            if(dis[v]==INF){
                dis[v] = dis[node] + 1;
                q.push(v);
            }
            else if(dis[node]<=dis[v]){
                shortestLen = min(shortestLen, dis[node] + dis[v] + 1);
                if(dis[node]==dis[v]){
                    return; // optimization here for shortest cycle detected early
                }
            }
        }
    }
}

void solve()
{
    cin>>N>>M;
    g.clear(); dis.clear();
    g.assign(N+1, vector<int>());
    dis.assign(N+1, INF);

    for(int i=0; i<M; i++){
        int a,b;
        cin>>a>>b;
        g[a].pb(b);
        g[b].pb(a);
    }

    for(int i=1; i<=N; i++){
        vector<int> dist(N+1, INF);
        dis = dist;
        bfs(i);
    }
    int ans = (shortestLen==INF) ? -1 : shortestLen;
    cout<<ans<<endl;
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