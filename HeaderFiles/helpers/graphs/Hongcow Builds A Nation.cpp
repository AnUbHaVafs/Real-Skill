#include <iostream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <deque>
#include <assert.h>
#include <queue>
#include <stack>
#include <set>
#include <map>
#include <stdio.h>
#include <string.h>
#include <utility>
#include <math.h>
#include <bitset>
#include <iomanip>

using namespace std;

const int N = (int)1e5 + 5, mod = (int)0;
int a[N], par[N], sz[N];
int find(int v) { return v == par[v] ? v : par[v] = find(par[v]); }
void unite(int u, int v)
{
    par[find(u)] = find(v);
}
int32_t main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m, k;
    cin >> n >> m >> k;
    for (int j = 0; j < N; ++j)
        par[j] = j;
    for (int j = 0; j < k; ++j)
    {
        cin >> a[j];
        a[j]--;
    }
    for (int j = 0; j < m; ++j)
    {
        int u, v;
        cin >> u >> v;
        --u, --v;
        unite(u, v);
    }
    for (int j = 0; j < n; ++j)
    {
        sz[find(j)]++;
    }
    int sum = n;
    int mx = 0;
    int res = 0;
    for (int j = 0; j < k; ++j)
    {
        int s = sz[find(a[j])];
        res += s * (s - 1) / 2;
        sum -= sz[find(a[j])];
        mx = max(mx, sz[find(a[j])]);
    }
    cout << mx * sum + sum * (sum - 1) / 2 + res - m << endl;
}
// #include<bits/stdc++.h>
// using namespace std;
// #define f first
// #define s second
// #define pii pair<int,int>
// #define vi vector<int>
// #define vvi vector<vector<int>>
// #define vpi vector<pii>


// void dfs(int node,int home, vvi & adj, vi &homes){
//     homes[node]=home;
//     for(int j=1;j<adj[node].size();j++){
//         int it = adj[node][j];
//         if(it==1 && homes[j]==0){
//             dfs(j,home,adj,homes);
//         }
//     }
// }

// void assignHomes(int node, int home, vvi &adj, vi &homes){
//     dfs(node,home,adj,homes);
// }

// int main(){
//     int n,m,k;
//     cin>>n>>m>>k;
//     vi govnHomes(k);
//     vi homes(n+1,0);
//     for(int i=0;i<govnHomes.size();i++)cin>>govnHomes[i];
//     vpi edges(m);
//     for(int i=0;i<m;i++)cin>>edges[i].f>>edges[i].s;

//     // create given graph -> adj
//     vvi adj(n+1,vi(n+1,0));
//     for(pii e:edges){
//         int u = e.f;
//         int v = e.s;
//         adj[u][v]=1;
//         adj[v][u]=1;
//     }
//     // assign homes to all connected else 0 - means no home
//     for(int home:govnHomes){
//         assignHomes(home,home,adj,homes);
//         // cout<<"-----"<<endl;
//     }
//     // iterate over adjMatrix to add new edges and keep cnt as incrementer and return. (all conds)(pick and not_pick)
//     int edgesCanAdd=0;
//     for(int i=1;i<=n;i++){
//         for(int j=1;j<=n;j++){
//             // possible edges to add
//             // i --> j
//             int isEdge = adj[i][j];
//             int homeA = homes[i];
//             int homeB = homes[j];
//             if(isEdge==1 || i==j || (homeA!=0 && homeB!=0 && homeA!=homeB))continue;
//             // this edge is valid
//             edgesCanAdd++;
//             adj[i][j]=1,adj[j][i]=1;
//             if(homeA==0 && homeB==0)continue;
//             if(homeA!=0 && homeA==homeB)continue;
//             int nodeWithNoHome = homeA==0?i:j;
//             int homeToAssign = homeA!=0?homeA:homeB;
//             assignHomes(nodeWithNoHome,homeToAssign,adj,homes);
//         }
//     }
//     cout<<edgesCanAdd<<endl;
//     return 0;
// }