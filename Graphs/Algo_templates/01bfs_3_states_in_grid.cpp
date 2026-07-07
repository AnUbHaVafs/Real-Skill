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

// Problem: min # of steps to reach F from S if you can break atmost k walls.
using state = pair<pii,int>;
int n, m, k;
string arr[1000];

bool check_inside(int x, int y){
    if(x>=0 && x<n && y>=0 && y<m)return 1;
    return 0;
}

int dist[1001][1001][11];
// Step 1: st of new graph formulation and power(dist for bfs)
void bfs(state st){
    // Step 2: default cases with ds
    for(int i=0; i<n; i++)for(int j=0; j<m; j++)for(int z=0; z<=k; z++)dist[i][j][z]=100; // since k(wall max can be broken) atmost 100
    queue<state> q;

    // Step 3: initialize bfs
    q.push(st);
    dist[st.f.f][st.f.s][st.s] = 0;

    // Step 4 (substeps)
    while(!q.empty()){ // Start
        state cur = q.front(); // level
        q.pop();
        for(int i=0; i<4; i++){ // choices
            int nx = cur.f.f + dx[i];
            int ny = cur.f.s + dy[i];

            if(check_inside(nx,ny)){ // check
                int nwalls = cur.s + (arr[nx][ny] == '#' ? 1 : 0);
                if(nwalls>k)continue; // check
                // relax
                if(dist[nx][ny][nwalls] > dist[cur.f.f][cur.f.s][cur.s] + 1){ // relax (vis in bfs)
                    dist[nx][ny][nwalls] = dist[cur.f.f][cur.f.s][cur.s] + 1;
                    q.push({{nx,ny}, nwalls}); // move
                }
            }
        }
    }
}

void solve()
{
    cin>>n>>m>>k;
    pii s,e;
    for(int i=0; i<n; i++){
        cin>>arr[i];
        for(int j=0; j<m; j++){
            if(arr[i][j]=='S'){
                s = {i,j};
            }
            else if(arr[i][j]=='F'){
                e = {i,j};
            }
        }
    }
    bfs({s, 0});
    // for(int i=0; i<n; i++){
    //     for(int j=0; j<m; j++){
    //         cout<<dist[i][j][0]<<"\t";
    //     }
    //     cout<<endl;
    // }
    // for(int i=0; i<n; i++){
    //     for(int j=0; j<m; j++){
    //         cout<<dist[i][j][1]<<"\t";
    //     }
    //     cout<<endl;
    // }
    int ans = INF;
    for(int i=0; i<=k; i++){
        ans = min(ans, dist[e.f][e.s][i]);
    }
    cout<<ans<<endl;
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

/*
5 5 1
S#...
##.#.
...#.
####.
.F...
*/