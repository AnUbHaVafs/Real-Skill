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

int n,m;
vector<vector<int>> g;

vector<int> col;
vector<int> par;
vector<int> any_cycle;
vector<int> cnt_cycles; // (find the nodes that are part of some cycles) // cnt_cycles[i]--> ith node is a part of how many cycles.
vector<int> prefixOrder; // +1 on start of cycles, -1 on hits where cycle started (before that create a traversal order in an array)
int cycles = 0;
bool isCycle = false;


void dfs(int node, int parent){
    // FUNCTION
    par[node] = parent;
    col[node] = 2;
    // END
    for(auto v: g[node]){
        // if(v==parent)continue; // for undirected graphs (otherwise every edge will become back-edge for parent)
        if(col[v]==1){ // node-v : forward edge (2->1) (v is unvisited) 
            dfs(v, node);
        }
        else if(col[v]==2){ // node-v : backward edge (2->2) (cycle represents, pointing to the back of current exploration path)
            cycles++; // therefore
            
            // We found a cycle
            if(!isCycle){ // node-v (v: starting pt of cycle) and node: is the hit, from where we get the cycle
                // first cycle but you can also find all cycles here
                int temp = node;  // use parents to go backwards from curr node to ancestor until it is v.
                while(temp!=v){
                    any_cycle.pb(temp);
                    temp = par[temp];
                }
                any_cycle.pb(temp);
                reverse(ALL(any_cycle));

                // other logic (partial sum on trees)
                cnt_cycles[node] = +1; // node: where cycle hit
                cnt_cycles[par[v]] = -1; // par[v]: node which is just not a part of cycle in backward ways
                isCycle = 1;
            }
        }
        else if(col[v]==3){ // node -> v : (2->3 (vis but not part of current exploration path (forward edge + vis)))  cross edge

        }
    }
    col[node] = 3;
    prefixOrder.push_back(node); // order in which they become 3 (bottom-to-top)
}


void solve()
{
    cin>>n>>m;
    g.assign(n+1, vector<int>());
    col.assign(n+1,1);    
    par.assign(n+1,1);    
    cnt_cycles.assign(n+1,0);    
    for(int i=0; i<m; i++){
        int a,b;
        cin>>a>>b;
        g[a].pb(b);
    }

    for(int i=1; i<=n; i++){
        // cycles detection in all components
        if(col[i]==1){
            dfs(1,-1);
        }
    }
    cout<<(cycles>0 ? "Cycle(s) present": "Acyclic Graph")<<endl;
    cout<<cycles<<endl;

    for(auto v: any_cycle){
        cout<<v<<" ";
    }
    cout<<endl;

    for(auto v: prefixOrder){
        cnt_cycles[par[v]] += cnt_cycles[v];
    }

    int cnt_nodes = 0;
    for(int i=1; i<=n; i++){
        if(cnt_cycles[i]>0){
            // cnt_cycles[i]: node is a part of how many back-edge cycles
            cnt_nodes++;
        }
    }
    cout<<"Nodes that are part of any backward_edge cycles: "<<cnt_nodes<<endl;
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

// 4 3 7 6 5 10 9 8 2 1
//  1   2   3   4   5   6   7   8   9   10
// +2           -1         -1
//      +2  +1     +1   +1