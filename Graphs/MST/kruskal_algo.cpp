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

// rank here --> is size of components (can be heights too)
struct UnionFind{
    int n, set_size, *parent, *rank;
    UnionFind(){}
    UnionFind(int a){n = set_size = a;parent = new int[n+1];rank = new int[n+1];
        for(int i=1; i<=n; i++) parent[i]=i, rank[i]=1;}
    int find(int x){
        if(x != parent[x]){
            return parent[x] = find(parent[x]);
        }
        return x;
    }    
    void merge(int x, int y) {int xroot = find(x), yroot = find(y);
        if(xroot != yroot){
            if(rank[xroot] >= rank[yroot]){
                parent[yroot] = xroot, rank[xroot] += rank[yroot];}
            else {parent[xroot] = yroot, rank[yroot] += rank[xroot];}    
            set_size -= 1;}
    }
    void reset(){
        set_size=n;for(int i=1; i<=n; i++) parent[i]=i,rank[i]=1;
    }
    int size() {return set_size;}
    void print() {for(int i=1; i<=n; i++)cout << i << " -> " << parent[i] << "\n";}
};


// TC = ElogE + (E+V)*alpha(V)  
// [-alpha(v): auckerman func for DSU TC.]
vector<vector<pii>> g; // mst graph to process further

void solve()
{
    int n, m;
    cin >> n >> m;

    UnionFind uf(n);
    
    vector<pair<int, pii>> edgelist;

    int a,b,c;
    for(int i=0; i<m; i++){
        cin>>a>>b>>c;
        edgelist.push_back({c,{a,b}});
    }
    sort(ALL(edgelist));

    int mst_cost = 0;
    int cnt = 0; // to keep track of count of edges u added // to determine MST is possible/valid or not (ig g is connected --> yes)

    for(auto v: edgelist){
        int x = v.second.first;
        int y = v.second.second;

        if(uf.find(x)!=uf.find(y)){
            cnt++;
            mst_cost+=v.first;
            uf.merge(x,y);
            g[x].pb({y, v.first});
            g[y].pb({x, v.first}); // undirected mst graph to process further for any additional problem
        }
    }
    if(cnt!=n-1){
        cout<<"No Solution (not connected)"<<endl;
    }
    else{
        cout<<mst_cost<<endl;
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