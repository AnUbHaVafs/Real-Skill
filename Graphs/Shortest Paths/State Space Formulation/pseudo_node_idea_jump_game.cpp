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

int N,A,B;
unordered_map<int, vector<pii>> g;

int D = 0;
vector<ll> dis;
vector<int> vis;

using state = pair<ll, int>;

void dijkstra(state st_node){
    for(int i=1; i<=N+D; i++){
        dis[i] = LLINF;
    }

    priority_queue<state> pq;

    dis[st_node.s] = 0;
    pq.push(mp(-st_node.f, st_node.s));

    while(!pq.empty()){
        state node = pq.top(); pq.pop();
        int w = -node.f;
        int curr_node = node.s;

        if(vis[node.s]==1)continue;
        vis[node.s] = 1;

        for(auto v: g[node.s]){
            if(dis[v.f] > dis[node.s] + v.s){
                dis[v.f] = dis[node.s] + (ll)v.s;
                pq.push(mp(-dis[v.f], v.f));
            }
        }
    }
}

void solve()
{
    g.clear();
    vis.clear();
    dis.clear();
    D = 0;

    cin>>N>>A>>B;
    for(int i=1; i<=N; i++){
        int a;
        cin>>a;
        if(i-1>=1){
            g[i].pb(mp(i-1, B));
        }
        if(i+1<=N){
            g[i].pb(mp(i+1, B));
        }
        // distincts
        if(!g[N+a].size()){
            D++;
        }
        // bridge optimization
        g[N+a].pb(mp(i,A));
        g[i].pb(mp(N+a,0));
    }
    int src;
    cin>>src;

    dis.assign(N+1+D, LLINF);
    vis.assign(N+1+D, 0);

    dijkstra(mp(0, src));

    for(int i=1; i<=N; i++){
        cout<<dis[i]<<" ";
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