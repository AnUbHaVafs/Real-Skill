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
const int INF = 100;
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

/* 
    S # # . . .
    . . # # . .
    # . . . # .
    # # # # # .
    F . . . . .
*/
// PROBLEM 2 : FIND MINIMUM DISTANCE / SHORTEST PATH TO REACH S->F IF YOU CAN BREAK ATMOST K WALLS.

int N,M,K;
vector<vector<char>> arr;

using state = pair<pair<int,int>,int>;

bool is_valid(int x, int y){
    if(x>=0 && x<N && y>=0 && y<M){
        return 1;
    }
    return 0;
}

vector<state> neighbours(state node){
    vector<state> neighs;
    for(int i=0; i<4; i++){
        int nx = node.f.f + dx[i];
        int ny = node.f.s + dy[i];
        if(is_valid(nx,ny)){
            int z = node.s;
            if(arr[nx][ny]=='#'){
                z += 1;
            }
            if(z>K)continue;
            neighs.pb({{nx,ny},z});
        }
    }
    return neighs;
}

vector<vector<vector<int>>> dis;

void bfs(state st_node){
    for(int i=0; i<N; i++){
        for(int j=0; j<M; j++){
            for(int k=0; k<=K; k++){
                dis[i][j][k] = INF;
            }
        }
    }

    queue<state> q;
    dis[st_node.f.f][st_node.f.s][st_node.s] = 0;
    q.push(st_node);

    while(!q.empty()){
        state node = q.front(); q.pop();

        for(state v: neighbours(node)){
            // pre-condition
            // condition
            // relax
            if(dis[v.f.f][v.f.s][v.s] > dis[node.f.f][node.f.s][node.s] + 1)
            {
                dis[v.f.f][v.f.s][v.s] = dis[node.f.f][node.f.s][node.s] + 1;
                q.push(v);
            }
        }
    }

}

void solve()
{
    cin>>N>>M>>K;
    arr.clear();
    dis.clear();
    arr.assign(N, vector<char>(M));
    dis.assign(N, vector<vector<int>>(M, vector<int>(K+1, INF)));

    pii st, en;
    for(int i=0; i<N; i++){
        for(int j=0; j<M; j++){
            cin>>arr[i][j];
            if(arr[i][j]=='S'){
                st = {i,j};
            }
            else if(arr[i][j]=='F'){
                en = {i,j};
            }
        }
    }

    bfs({st, 0});

    for(int i=0; i<N; i++){
        for(int j=0; j<M; j++){
            cout<<"[";
            for(int k=0; k<=K; k++){
                cout<<dis[i][j][k]<<",";
            }
            cout<<"]"<<" ";
        }
        cout<<endl;
    }

    int ans = INF;
    for(int k=0; k<=K; k++){
        ans = min(ans, dis[en.f][en.s][k]);
    }
    cout<<ans<<endl;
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