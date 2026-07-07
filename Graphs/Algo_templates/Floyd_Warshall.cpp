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

int dis[404][404];
// int par[404][404];

// void printPath(int i, int j){
//     if(i!=j)printPath(i, par[i][j]);
//     cout<<j<<endl;    
// }
// n<400 --> easily use Floyd Warshall's algorithm

void solve()
{
    int N,M;
    cin>>N>>M;

    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            if(i!=j)dis[i][j] = INF;
        }
    }

    for(int i=0; i<M; i++){
        int a,b,c;
        cin>>a>>b>>c;
        dis[a][b] = min(dis[a][b], c); // if there are multiple edges
    }

    // for(int i=0; i<N; i++){
    //     for(int j=0; j<N; j++){
    //         par[i][j] = i; // if there is no intermediate node from i to j and then i will be par.
    //     }
    // }

    // printing Path and shortest Dist
    // for(int k=0; k<N; k++){
    //     for(int i=0; i<N; i++){
    //         for(int j=0; j<N; j++){
    //             if (dis[i][j] < dis[i][k] + dis[k][j]){
    //                 dis[i][j] = min(dis[i][j], dis[i][k] + dis[k][j]);
    //                 par[i][j] = par[k][j]; // if we can reach j from any other node with better shorter dist, then update previ i with k
    //             }
    //         }
    //     }
    // }
    // printPath(i,j)

    // Reachability // mark all dis[i][j] == 0 // as initially all nodes are unreahcable
    // if(dis[i][j]!=INF) // j is reachable
    // for(int k=0; k<N; k++){
    //     for(int i=0; i<N; i++){
    //         for(int j=0; j<N; j++){
    //             dis[i][j] = dis[i][j] | (dis[i][k] & dis[k][j]); 
    //         }
    //     }
    // }

    // shortest Cycle Len // dis[i][i]
    for(int k=0; k<N; k++){
        for(int i=0; i<N; i++){
            for(int j=0; j<N; j++){
                dis[i][j] = min(dis[i][j], dis[i][k] + dis[k][j]);
            }
        }
    }
    // int ans = INF;
    // for(int i=0; i<N; i++){
    //     ans = min(ans, dis[i][i]);
    // }
    // cout<<ans<<endl;

    // detect -ve cycle
    // if shortest cycle len < 0 ==> -ve cycle exists
    // if(ans<0){
    //     cout<<"Yes"<<endl;
    // }
    // else{
    //     cout<<"No"<<endl;
    // }

    // dis[i][i] == 0 // 2 poss : 1. 0-cost cycle 2. Non-reachable
    // 1. if(reach[i][i] && dis[i][i]==0) // 0-cost cycle // points to calculated using FW but 0-cost cycle
    // 2. if(!reach[i][i] && dis[i][i]==0) // cycle // points tot iniial defualt values

    // Diameter -> longest shortest Path b/w any i to j
    // take the max of all whole i,j except those 1e9 distances (non-reachable) // _. means longest among all shortest distances
    // if(i!=j) dis[i][j] = 1e9 to initialize the FW matrix.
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