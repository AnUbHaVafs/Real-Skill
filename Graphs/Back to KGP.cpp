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
vector<vector<pii>> g;
vector<int> vis;
vector<ll> dis;
vector<int> paths, minEs, maxEs;

using state = pair<ll, int>;

void dijkstraBfs(int st_node){
    priority_queue<state> pq;
    dis[st_node] = 0; paths[st_node] = 1; minEs[st_node] = 0; maxEs[st_node] = 0;
    pq.push({-0, st_node});

    while(!pq.empty()){
        state node = pq.top(); pq.pop();

        if(vis[node.s]==1)continue;
        vis[node.s] = 1;

        for(auto v: g[node.s]){
            int neigh = v.f;
            int wt = v.s;
            // 1st relaxation
            if (dis[neigh] > dis[node.s] + (ll)wt) {
                dis[neigh] = dis[node.s] + (ll)wt;
                paths[neigh] = paths[node.s];
                minEs[neigh] = minEs[node.s] + 1;
                maxEs[neigh] = maxEs[node.s] + 1;
                pq.push({-dis[neigh], neigh});
            }
            else if (dis[neigh] == dis[node.s] + (ll)wt) {
                dis[neigh] = dis[node.s] + (ll)wt;
                paths[neigh] = (paths[neigh] + paths[node.s]) % MOD;
                minEs[neigh] = min(minEs[neigh], minEs[node.s] + 1);
                maxEs[neigh] = max(maxEs[neigh], maxEs[node.s] + 1);
                pq.push({-dis[neigh], neigh});
            }
        }
    }
}

void solve()
{
    cin>>N>>M;
    g.clear(); vis.clear(); dis.clear(); paths.clear(); minEs.clear(); maxEs.clear();
    g.assign(N+1, vector<pii>());
    vis.assign(N+1, 0);
    dis.assign(N+1, LLINF);
    paths.assign(N+1, 0);
    minEs.assign(N+1, 0);
    maxEs.assign(N+1, 0);
    for(int i=0; i<M; i++){
        int a,b,c;
        cin>>a>>b>>c;
        g[a].pb({b,c});
    }

    dijkstraBfs(1);
    if(dis[N]!=LLINF){
        cout << dis[N] << " " << paths[N] << " " << minEs[N] << " " << maxEs[N];
    }
    else{
        cout<<"-1"<<endl;
    }
    cout<<endl;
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