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
vector<int> topo, indeg;

void Kahns(){
    priority_queue<int> pq;

    for(int i=1; i<=N; i++){
        if(indeg[i]==0)pq.push(-i);
    }

    while(!pq.empty()){
        int node = -pq.top();
        pq.pop();
        topo.pb(node);
        for(int v: g[node]){
            indeg[v]--;
            if(indeg[v]==0){
                pq.push(-v);
            }
        }
    }
}

void solve()
{
    cin>>N>>M;
    g.clear();
    topo.clear();
    indeg.clear();
    g.assign(N+1, vector<int>());
    indeg.assign(N+1, 0);

    for(int i=0; i<M; i++){
        int a,b;
        cin>>a>>b;
        g[a].pb(b);
        indeg[b]++;
    }

    Kahns();

    if(topo.size()!=N){
        cout<<"-1"<<endl;
        return;
    }

    for(auto v: topo){
        cout<<v<<" ";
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