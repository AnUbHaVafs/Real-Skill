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
vector<vector<pii>>g;
vector<pair<pii,int>> edges;
vector<ll> dis;

using state = pair<ll, int>;

void solve()
{
    cin>>N>>M;
    g.clear(); dis.clear(); edges.clear();
    g.assign(N+1, vector<pii>());
    dis.assign(N+1,-LLINF);
    for(int i=0; i<=M; i++){
        int a,b,c;
        cin>>a>>b>>c;
        g[a].pb({b,c});
        edges.pb({{a,b},c});
    }

    dis[1] = 0;
    // Bellman Ford's algo
    for(int j=1; j<=N; j++){
        for(int i=0; i<M; i++){
            int u = edges[i].f.f;
            int v = edges[i].f.s;
            int wt = edges[i].s;
            if(dis[u]!=-LLINF && dis[v]<dis[u]+wt){
                if(j==N){
                    cout<<-1<<endl;
                    return;
                }
                dis[v] = dis[u] + (ll)wt;
            }
        }
    }

    cout<<dis[N]<<endl;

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