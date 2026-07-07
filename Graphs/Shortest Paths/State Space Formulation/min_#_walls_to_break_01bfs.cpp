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

/* 
    S # # . . .
    . . # # . .
    # . . . # .
    # # # # # .
    F . . . . .
*/
// PROBLEM 1 : FIND MINIMUM NUMBER OF WALLS NEEDS TO BROKE TO REACH S->F.
// 0-1 bfs
int N,M;
vector<vector<char>> arr;

using state = pair<int,int>;

int dis[1001][1001];

bool is_valid(int x, int y){
    if(x>=0 && x<N && y>=0 && y<M){
        return 1;
    }
    return 0;
}

vector<state> neighbours(state node){
    vector<state> neighs;
    for(int i=0; i<4; i++){
        int nx = node.f + dx[i];
        int ny = node.s + dy[i];
        if(is_valid(nx,ny)){
            neighs.pb({nx,ny});
        }
    }
    return neighs;
}

void bfs01(state st_node){
    for(int i=0; i<N; i++){
        for(int j=0; j<M; j++){
            dis[i][j] = INF;
        }
    }

    deque<state> dq;
    dis[st_node.f][st_node.s] = 0;
    dq.push_front(st_node);

    while(!dq.empty()){
        state node = dq.front(); dq.pop_front();

        for(state v: neighbours(node)){
            // pre-condition
            // condition
            int edge_w = 0;
            if(arr[v.f][v.s]=='#'){
                edge_w = 1;
            }
            // relax
            if(dis[v.f][v.s] > dis[node.f][node.s] + edge_w){
                dis[v.f][v.s] = dis[node.f][node.s] + edge_w;
                // 0-1 bfs
                if(edge_w == 0){
                    dq.push_front(v);
                }
                else if(edge_w == 1){
                    dq.push_back(v);
                }
            }
        }
    }

}

void solve()
{
    cin>>N>>M;
    arr.clear();
    arr.assign(N, vector<char>(M));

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

    bfs01(st);

    for(int i=0; i<N; i++){
        for(int j=0; j<M; j++){
            cout<<dis[i][j]<<" ";
        }
        cout<<endl;
    }

    if(dis[en.f][en.s]==INF){
        cout<<"Not possible to reach"<<endl;
    }
    else{
        cout << dis[en.f][en.s] << endl;
    }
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