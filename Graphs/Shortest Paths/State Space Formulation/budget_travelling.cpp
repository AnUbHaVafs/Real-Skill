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
vector<pair<int,int>> edge_w;
int A,B,C;

using state = pii;

int dis[10010][101];
int vis[10010][101];
int cost[10010];

void dijkstra(pii st_node){
    for(int i=0; i<=N; i++){
        for(int k=0; k<=C; k++){
            dis[i][k] = INF;
            vis[i][k] = 0;
        }
    }

    priority_queue<pair<int,state>> pq;

    dis[st_node.f][st_node.s] = 0;
    pq.push({-0, st_node});

    // curr_state = {node, fuel_left} // always keep here to remember

    while(!pq.empty()){
        auto node = pq.top(); pq.pop();
        int curr_cost = -node.f;
        state curr_state = node.s; // curr state

        // visited check
        if(vis[curr_state.f][curr_state.s]==1)continue;
        vis[curr_state.f][curr_state.s] = 1;

        // transitions
        // neighbours
        for(auto v: g[curr_state.f]){
            // fuel_left >= fuel_required to reach v
            if(curr_state.s >= v.s){ // normal check(s) for valid_transition
                if(!vis[v.f][curr_state.s-v.s] && dis[v.f][curr_state.s-v.s] > curr_cost + 0){ // cost added is 0 only fuel_left shrinked in edge
                    dis[v.f][curr_state.s-v.s] = curr_cost;
                    pq.push({-dis[v.f][curr_state.s-v.s], {v.f, curr_state.s-v.s}});  // you can use make_pair as well
                }
            }
        }
        // refuel (self_loop)
        if(curr_state.s < C){
            if(!vis[curr_state.f][(curr_state.s + 1)] && dis[curr_state.f][(curr_state.s + 1)] > curr_cost + cost[curr_state.f]){
                dis[curr_state.f][(curr_state.s + 1)] = curr_cost + cost[curr_state.f];
                pq.push({-dis[curr_state.f][(curr_state.s + 1)], {curr_state.f, curr_state.s + 1}});
            }
        }
    }
}

void solve()
{
    cin>>N>>M;
    g.assign(N+1, vector<pii>());

    for(int i=0; i<M; i++){
        int a,b,c;
        cin>>a>>b>>c;
        g[a].pb({b,c});
        g[b].pb({a,c});
    }
    for(int i=1; i<=N; i++){
        cin>>cost[i];
    }
    cin>>A>>B>>C;

    dijkstra({A,0}); // graph ka node pass krdo bs // {node, fuel_left} 

    int ans = INF;
    for(int fuel=0; fuel<=C; fuel++){
        ans = min(ans, dis[B][fuel]);
    }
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