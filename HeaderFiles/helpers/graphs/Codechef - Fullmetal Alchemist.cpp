#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second
#define pii pair<int, int>
#define vi vector<int>
#define vc vector<char>
#define vvi vector<vector<int>>
#define vvc vector<vector<char>>
#define vpi vector<pii>
#define vpip vector<pair<int,pii>>
typedef long long ll;

class Edge
{
public:
    int u, v, w;
    Edge(int u, int v, int w)
    {
        this->u = u;
        this->v = v;
        this->w = w;
    }
};

class SortEdge
{
public:
    ll u, v, w;
    SortEdge(ll w, ll u, ll v)
    {
        this->w = w;
        this->u = u;
        this->v = v;
    }
    static bool compareByW(const SortEdge &a, const SortEdge &b)
    {
        return a.w < b.w;
    }
};

vi par;
vi sz;
ll find(ll v) { return v == par[v] ? v : par[v] = find(par[v]); }
void unite(ll u, ll v)
{   
    par[find(u)] = find(v);
}
void makeset(ll n, ll startInd=0)
{
    for (ll i=0+startInd; i<n+startInd; i++)
        par[i] = i;
}

ll findDist(ll r1, ll r2, vector<vector<char>>& grid){
    ll dist=0;
    for(int i=0;i<grid[0].size();i++){
        dist=max(dist,(ll)abs(grid[r1][i]-grid[r2][i]));
    }
    return dist;
}

bool compareSortEdge(const SortEdge &a, const SortEdge &b)
{
    return a.w < b.w;
}

int main()
{
    // input
    ll n,m;
    cin >> n>>m;
    par.resize(n+1);
    sz.resize(n+1);
    makeset(n,1);

    vector<vector<char>> grid(n,vector<char>(m));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>grid[i][j];
        }
    }
    
    ll ans=0;
    ll edgesCnt=0;
    // distance b/w every possible distinct pair of rows
    vector<SortEdge> edges;
    for(ll i=0;i<n-1;i++){
        for(ll j=i+1;j<n;j++){
            // {i,j} -> distinct pairs of rows / nodes
            ll dist = (ll)findDist(i,j,grid);
            // cout<<i<<j<<"dist-->"<<dist<<endl;
            edges.push_back(SortEdge(dist,i,j));
        }
    }
    // Step 1: sort
    sort(edges.begin(), edges.end(), compareSortEdge);

    // MST, kruskal's algo
    for(auto e:edges){
        ll w = e.w;
        ll u = e.u;
        ll v = e.v;
        ll pu = find(u), pv=find(v);
        if(edgesCnt==n-1)break;
        if(pu!=pv){
            ans=max(ans,w);
            unite(u,v);
            edgesCnt++;            
        }
    }
    cout<<ans<<endl;
    
    

    return 0;
}