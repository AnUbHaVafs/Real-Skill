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
#define printArr(arr, n)        \
    do {                        \
        for(int i = 0; i < n; i++) \
            cout << arr[i] << " "; \
        cout << endl;           \
    } while(0)

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

/*
Problem -
    Given a simple graph, output the number of simple cycles in it.
    A simple cycle is a cycle with no repeated vertices or edges.
Thinking - 
    1. Why simple graph ? - becuase then there can exists multiple edges b/w same nodes and self loop cycles as well - difficult
    2. Why not just traversing over each node for disconnected components case and doing dfs on them will not work here?
       because same cycles can be counted multiuple times so therefor this approach is tsaken into account.
*/

#define int long long
int N,M;
bool isEdge[21][21];
int dp[21][(1<<20)]; // Why ? (Other N! soltuions exists (due to backtracking) there -> N*N(2^N) soln.)
int curr; // ndoe from where we start exploring and return to same as well

int dfs(int pos, int vis, int sz){
    if(dp[pos][vis]!=-1){
        return dp[pos][vis];
    }

    int ans = 0;
    if(sz>2 && isEdge[pos][curr]){ // if neigh is curr node and parent!=curr
        ans++;
    }
    for(int i=curr; i<N; i++){ // to avoid cnting same cycle multiple times (1->2->3->1) (from 1-ans=2, from 2-ans=0(because from 2 we cannot ever got to 1 in its way to cform cycle since 1<2 anmd same for 3,4,5...)) so therefore each cycle can be cnted twicde (1-2-3-1/1-3-2-1 -> ans/2)
        if(vis&(1<<i))continue; // simple cycle not formed
        if(isEdge[pos][i]){ // neigh
            ans += dfs(i, (vis|(1<<i)), sz+1);
        }
    }
    return dp[pos][vis] = ans;
}

void solve()
{
    cin>>N>>M;
    for(int i=1;i<=M;i++){
        int a,b;
        cin>>a>>b;
        --a; --b;
        isEdge[a][b] = isEdge[b][a] = true; // 0-based nodes easier to deal with 0-based bits indexing
    }
    int ans = 0;
    for(int i=0; i<N; i++){
        curr = i;
        SET(dp); // imp.
        ans += dfs(i, (1<<i), 1);
    }
    cout<<ans/2<<endl;
}

signed main()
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