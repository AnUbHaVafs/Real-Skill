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

// 1.bfs mentality: level-wise info store krta hai
// 2. dist[i]: shortest dist node -> srce.
// 3.  Using par[] --> shortest path from start -> end.
// 4. In case, multiple start, one end, start bfs from end. 
void solve()
{
    cin>>n>>m;
    g.resize(n+1);
    for(int i=0; i<m; i++){
        int a,b;
        cin>>a>>b;
        g[a].pb(b);
    }

    int src, end;
    cin>>src>>end;

    // bfs code
    vector<int> dist(n+1, -1);
    queue<int> q;
    vector<int> par(n+1);

    q.push(src);
    dist[src] = 0;
    while(!q.empty()){
        int curr = q.front();
        q.pop();

        for(int nei: g[curr]){
            if(dist[nei]==-1){
                dist[nei] = dist[curr] + 1;
                // curr -> nei
                par[nei] = curr;
                q.push(nei);
            }
        }
    }

    for(int i=1; i<=n; i++){
        cout<<dist[i]<<" ";
    }
    cout<<endl;

    // dist[u] == -1 // Node u is not reachable fromt src.

    // Print shortest path Src to End
    if(dist[end]==-1){
        cout<<"-1"<<endl;
    }
    else{
        vector<int> path;
        int temp = end;
        while(temp!=src){
            path.push_back(temp);
            temp = par[temp];
        }
        path.pb(src);
        reverse(ALL(path));

        cout<<"Shortest Path from "<<src<<" to "<<end<<" :"<<endl; 
        for(int u: path){
            cout<<u<<" ";
        }
        cout<<endl;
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