#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

typedef pair<int, int> pii;
typedef pair<int, pii> edge;
typedef long long i64;

const int MAX = 100009;
const int MOD = 1000000000;

vector<edge> G;
int parent[MAX];
i64 cnt[MAX], sum[MAX];

int find(int u)
{
    if (u != parent[u])
        parent[u] = find(parent[u]);
    return parent[u];
}

int main()
{
    int n, e, u, v, w, i;
    i64 res, cu, cv;
    scanf("%d %d", &n, &e);
    for (i = 0; i < e; i++)
    {
        scanf("%d %d %d", &u, &v, &w);
        G.push_back(edge(w, pii(u, v)));
    }
    sort(G.begin(), G.end());
    for (i = 0; i < e; i++)
        sum[i] = G[i].first + (i > 0 ? sum[i - 1] : 0);
    for (i = 1; i <= n; i++)
    {
        parent[i] = i;
        cnt[i] = 1;
    }
    for (res = 0, i = G.size() - 1; i >= 0; i--)
    {
        u = find(G[i].second.first);
        v = find(G[i].second.second);
        if (u != v)
        {
            cu = cnt[u], cv = cnt[v];
            res += (cu * cv) * sum[i];
            if (res > MOD)
                res %= MOD;
            parent[u] = parent[v];
            cnt[find(G[i].second.first)] = cu + cv;
            cnt[find(G[i].second.second)] = cu + cv;
        }
    }
    printf("%lld\n", res);
    return 0;
}


// #include <bits/stdc++.h>
// using namespace std;
// #define f first
// #define s second
// #define pii pair<int, int>
// #define vi vector<int>
// #define vvi vector<vector<int>>
// #define vpi vector<pii>
// #define vpip vector<pair<int,pii>>

// class Edge
// {
// public:
//     int u, v, w;
//     Edge(int u, int v, int w)
//     {
//         this->u = u;
//         this->v = v;
//         this->w = w;
//     }
// };

// vi par;
// vi sz;
// const int MAX = 100009;
// const int MOD = 1000000000;

// int find(int v) { return v == par[v] ? v : par[v] = find(par[v]); }
// void unite(int u, int v)
// {
//     par[find(u)] = find(v);
// }
// void makeset(int n, int startInd)
// {
//     for (int i=0+startInd; i<n+startInd; i++)
//         par[i] = i;
// }

// int main()
// {
//     // input
//     int n;
//     cin >> n;
//     int e;
//     cin >> e;
//     vpip edges;
//     for(int i=0;i<e;i++){
//         int u, v, w;
//         cin>>u>>v>>w;
//         edges.push_back({w,{u,v}});
//     }
//     //setup
//     par.resize(n+1);
//     sz.resize(n+1);
//     makeset(n,1);
//     vector<int>sum(n);
//     for(int i=0;i<n;i++){sum[i]=edges[i].first + (i>0?sum[i-1]:0);}
//     // Step 1 : sort
//     sort(edges.begin(),edges.end());
//     // Step 2: findPar based logic
//     int res=0;
//     int i=0;
//     for(res=0,i=edges.size()-1;i>=0;i--){
//         int u = find(edges[u].second.first);
//         int v = find(edges[u].second.second);
//         if(u!=v){
//             // Step 3: Union based logic
//             res += sz[u]*sz[v]*sum[i];
//             if(res > MOD) res %= MOD;
// 			par[u] = par[v];
// 			sz[find(edges[i].second.first)] = sz[u] + sz[v];
// 			sz[find(edges[i].second.second)] = sz[u] + sz[v];
//         }
//     }
//     cout<<res<<endl;
//     return 0;
// }