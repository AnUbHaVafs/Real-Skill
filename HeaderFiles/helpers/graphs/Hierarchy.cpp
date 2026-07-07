#include<bits/stdc++.h>
using namespace std;
#define f first
#define s second
#define pii pair<int,int>
#define vi vector<int>
#define vvi vector<vector<int>>
#define vpi vector<pii>

class Edge{
    public:
    int u,v,w;
    Edge(int w, int u, int v){
        this->u=u;
        this->v=v;  
        this->w=w;
    }
    bool operator<(const Edge& newEdge){
        return w<newEdge.w;
    }
};

vi par;
vi sz;
int find(int v){return v==par[v]?v:par[v]=find(par[v]);}
void unite(int u, int v){
    par[find(u)]=find(v);
}
void makeset(int n){
    for(int i=0;i<n;i++)par[i]=i;
}

int main(){
    int n;
    cin>>n;
    vi qual(n);
    for(int i=0;i<n;i++)cin>>qual[i];
    int m;
    cin>>m;
    vector<Edge>edges;
    for(int i=0;i<m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        --u,--v;
        edges.push_back(Edge(w, u, v));
    }
    par.resize(n);
    sz.resize(n);
    makeset(n);

    // kruskal's algorithm (sorting of edges(remember proposal)+ DSU)
    int mstEdges=0;
    int minW=0;
    sort(edges.begin(),edges.end());
    for(int i=0;i<m;i++){
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;
        if(qual[u]>qual[v] && par[v]==v){
            unite(v,u);
            mstEdges++;
            minW+=w;
        }
        if(mstEdges==n-1)break;
    }
    if(mstEdges<n-1)cout<<-1<<endl;
    else cout<<minW<<endl;

    return 0;
}

// for(int i=0;i<par.size();i++){
//     cout<<par[i]<<" ";
// }
// cout<<endl;
// for(int i=0;i<par.size();i++){
//     cout<<sz[i]<<" ";
// }