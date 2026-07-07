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
#define mp(x,y) make_pair(x,y)
#define two(X) (1<<(X))
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 100;
const ll LLINF = 1e18;

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2,1,-1,-2,-2,-1,1,2};
int kdy[8] = {-1,-2,-2,-1,1,2,2,1};
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

// Problem: min # of steps to reach F from S without breaking walls #.
/*
1
5 5
S#...
##.#.
...#.
####.
.F...
vector<string> arr

S # . . .
# # . # .
. . . # .
# # # # .
. F . . .
vector<vector<char>> arr

arr.resize(n);
for(int i=0; i<n; i++){
  arr[i].resize(m);
  for(int i=0; i<m; i++){
    cin>>arr[i][j];
  }
}
*/
int n, m;
vector<string> arr;
using state = pii;

vector<vector<int>> dis;
vector<vector<int>> ways;
vector<vector<state>> par;

bool isValid(int x, int y){
    if(x>=0&&x<n&&y>=0&&y<m&&arr[x][y]!='#'){
        return 1;
    }
    return 0;
}

vector<state> neighbours(state node){
    vector<state> neighs;
    for(int i=0; i<4; i++){
        int nx = node.f + dx[i];
        int ny = node.s + dy[i];
        if(isValid(nx,ny)){
            neighs.pb({nx,ny});
        }
    }
    return neighs;
}

void bfs(state st_node){
    dis.assign(n, vector<int>(m, INF));
    par.assign(n, vector<state>(m, {-1, -1}));
    ways.assign(n, vector<int>(m,0));

    queue<state> q;
    par[st_node.f][st_node.s] = {-1, -1};
    dis[st_node.f][st_node.s] = 0;
    ways[st_node.f][st_node.s] = 1;
    q.push(st_node);

    while(!q.empty()){
        state node = q.front();
        q.pop();

        for(state v:neighbours(node)){
            if(dis[v.f][v.s]==INF){
                dis[v.f][v.s] = dis[node.f][node.s] + 1;
                par[v.f][v.s] = node;
                ways[v.f][v.s] = ways[node.f][node.s];
                q.push(v);
            }
            else if(dis[v.f][v.s] == dis[node.f][node.s] + 1){
                ways[v.f][v.s] = (ways[v.f][v.s] + ways[node.f][node.s])%MOD;
            }
        }
    }
}

state s, e;

void print_path(){
    state curr = e;
    vector<state> path;
    while (curr != mp(-1, -1))
    { // par of start
        path.pb(curr);
        curr = par[curr.f][curr.s];
    }

    reverse(ALL(path));
    for (auto v : path)
    {
        cout << v.f << " " << v.s << endl;
    }
}

void solve()
{
    cin>>n>>m;
    arr.resize(n);
    for(int i=0; i<n; i++){
        arr[i].resize(m);
        for(int j=0; j<m; j++){
            cin>>arr[i][j];
            if(arr[i][j]=='S'){
                s = {i,j};
            }
            else if(arr[i][j]=='F'){
                e = {i,j};
            }
        }
    }


    bfs(s);
    if(dis[e.f][e.s]==INF){
        cout<<"Finish is not reachable\n";
    }
    else{
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                cout<<dis[i][j]<<"\t";
            }
            cout<<endl;
        }
        cout<<endl;
        cout<<dis[e.f][e.s]<<endl;
        cout<<endl;
        print_path();
        cout<<ways[e.f][e.s]<<endl;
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