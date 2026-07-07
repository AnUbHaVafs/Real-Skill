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

int n, m;
vector<string> arr;
vector<vector<int>> vis;

using state = pii;

bool is_valid(int x, int y){
    if(x>=0&&x<n&&y>=0&&y<m&&arr[x][y]!='#'){
        return 1;
    }
    return 0;
}

vector<state> neighbours(state node){
    vector<state> neigh;
    for(int i=0; i<4; i++){
        int nx = node.f + dx[i];
        int ny = node.s + dy[i];
        if(is_valid(nx,ny)){
            neigh.pb({nx,ny});
        }
    }
    return neigh;
}

void dfs(state node){
    // FUCNTION
    vis[node.f][node.s] = 1;
    // END
    for(state v: neighbours(node)){
        if(!vis[v.f][v.s]){
            dfs(v);
        }
    }
}

void solve()
{
    cin>>n>>m;
    arr.resize(n);
    for(int i=0; i<n; i++){
        cin>>arr[i];
    }
    vis.assign(n, vector<int>(m, 0));
    int cnt = 0;
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            if(arr[i][j]!='#' && !vis[i][j]){
                cnt++;
                dfs({i,j});
            }
        }
    }
    cout<<cnt<<endl;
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