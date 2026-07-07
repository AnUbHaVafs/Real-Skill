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
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

int n,m;

// find the shortest path from start to end in a grid 
void solve()
{
    cin>>n>>m;

    vector<vector<bool>> grid(n, vector<bool>(m, false));

    for(int i=0; i<n; i++){
        string s;
        cin>>s;
        for(int j=0; j<m; j++){
            if(s[j]=='*'){
                grid[i][j] = false;
            }
            else{
                grid[i][j] = true;
            }
        }
    }

    // BFS code
    int sx, sy, ex, ey;
    cin>>sx>>sy>>ex>>ey;

    vector<vector<int>> dist(n, vector<int>(m, -1));
    queue<pair<int, int>> q;

    // initialize values for bfs to start
    q.push({sx,sy});
    dist[sx][sy]=0;

    while(!q.empty()){
        auto it = q.front(); // level
        q.pop();

        int currx = it.first;
        int curry = it.second;

        for(int i=0; i<4; i++){ // choices
            int neix = currx + dx[i];
            int neiy = curry + dy[i];

            if(neix>=0 && neix<n && neiy>=0 && neiy<m){ // check(s)
                if(grid[neix][neiy]){
                    if(dist[neix][neiy]==-1){
                        dist[neix][neiy] = dist[currx][curry] + 1;
                        q.push({neix, neiy}); // move
                    }
                }
            }
        }

        if(dist[ex][ey]!=-1){ // early break optimization
            break;
        }
    }
    cout<<dist[ex][ey]<<endl;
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