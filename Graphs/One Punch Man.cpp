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
int dx[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
int dy[8] = {0, 0, -1, 1, 1, -1, -1, 1};
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

// Problem: min # of wall to break to reach F from S.
using state = pii;
int n, m;
string arr[1000];

bool check_inside(int x, int y){
    if(x>=0 && x<n && y>=0 && y<m)return 1;
    return 0;
}

int dist[1001][1001];
void bfs01(state st){
    for(int i=0; i<n; i++) for(int j=0; j<m; j++) dist[i][j] = INF;
    deque<state> dq;
    
    dq.push_front(st);
    dist[st.f][st.s] = 0;

    while(!dq.empty()){
        state cur = dq.front();
        dq.pop_front();
        for(int i=0; i<4; i++){
            int nx = cur.f + dx[i];
            int ny = cur.s + dy[i];

            if(check_inside(nx,ny)){
                if(dist[nx][ny] > dist[cur.f][cur.s] + 1){
                    dist[nx][ny] = dist[cur.f][cur.s] + 1;
                    dq.push_back({nx,ny});
                }
                if(arr[nx][ny]=='#'){ // wall -> 1-edge cost then punch
                    for(int i=0; i<8; i++){
                        int nnx = nx + dx[i];
                        int nny = ny + dy[i];
                        if(check_inside(nnx,nny)){
                            if(dist[nnx][nny] > dist[cur.f][cur.s] + 1){
                                dist[nnx][nny] = dist[cur.f][cur.s] + 1;
                                dq.push_back({nnx,nny});
                            }
                        }                                         
                    }                   
                }
                else{
                    if(dist[nx][ny] > dist[cur.f][cur.s]){ // 0-edge cost
                        dist[nx][ny] = dist[cur.f][cur.s];
                        dq.push_front({nx,ny});
                    }
                }
            }
        }
    }
}

void solve()
{
    cin>>n>>m;
    pii s,e;
    s = {0,0}; 
    e = {n-1, m-1};
    for(int i=0; i<n; i++){
        cin>>arr[i];
        for(int j=0; j<m; j++){
        }
    }
    bfs01(s);
    cout<<dist[e.f][e.s]<<endl;
    // for(int i=0; i<n; i++){
    //     for(int j=0; j<m; j++){
    //         cout<<dist[i][j]<<"\t";
    //     }cout<<endl;
    // }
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

/*
1
5 5
S#...
##.#.
...#.
####.
.F...
vector<string> arr
*/