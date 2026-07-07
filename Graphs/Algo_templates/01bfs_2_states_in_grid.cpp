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
                if(arr[cur.f][cur.s]=='#'){ // wall -> 1-edge cost
                    if(dist[nx][ny] > dist[cur.f][cur.s] + 1){ // relax dist // same as bfs but in that, in the first time only, we find the shortest path and only do then the check for vis only which is equivalent to relaxing the dist only.
                        dist[nx][ny] = dist[cur.f][cur.s] + 1;
                        dq.push_back({nx,ny});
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
    bfs01(s);
    cout<<dist[e.f][e.s]<<endl;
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
1
5 5
S#...
##.#.
...#.
####.
.F...
vector<string> arr
*/