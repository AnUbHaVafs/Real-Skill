// using ll = long long;
// #define SET(p) memset(p, -1, sizeof(p))
// #define CLR(p) memset(p, 0, sizeof(p))
// #define pii pair<int, int>
// #define ALL(x) (x).begin(), (x).end()
// #define psi pair<string, int>
// #define pb push_back
// #define f first
// #define s second
// #define mp(x, y) make_pair(x, y)
// #define two(X) (1<<(X))
// #define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
// const int MOD = 1e9+7;
// const int INF = 1e9;
// const ll LLINF = 1e18;
// int m,n;
// vector<vector<vector<ll>>> dis;
// vector<vector<vector<int>>> vis;
// vector<vector<int>> cost;
// int dx[4] = {-1, 1, 0, 0};
// int dy[4] = {0, 0, -1, 1};
// class Solution {
// public:
//     using state = pair<pii,int>;
//     void dijkstra(state st_node){
//         dis.resize(m);
//         vis.resize(m);
//         for(int i=0;i<m;i++){
//             dis[i].resize(n);
//             vis[i].resize(n);
//             for(int j=0;j<n;j++){
//                 dis.resize(2);
//                 vis.resize(2);
//                 dis[i][j][0] = LLINF;
//                 dis[i][j][1] = LLINF;
//                 vis[i][j][0] = 0;
//                 vis[i][j][1] = 0;
//             }
//         }
    
//         priority_queue<pair<int,state>> pq;
    
//         dis[st_node.f.f][st_node.f.s][st_node.s] = 0;
//         pq.push({1, st_node});
    
//         // curr_state = {node, fuel_left} // always keep here to remember
    
//         while(!pq.empty()){
//             auto node = pq.top(); pq.pop();
//             int curr_cost = -node.f;
//             state curr_state = node.s; // curr state
    
//             // visited check
//             if(vis[curr_state.f.f][curr_state.f.s][curr_state.s]==1)continue;
//             vis[curr_state.f.f][curr_state.f.s][curr_state.s] = 1;
    
//             // transitions
//             // neighbours
//             for(int i=0;i<4;i++){
//                 int ni = curr_state.f.f+dx[i], nj = curr_state.f.s+dy[i], np = curr_state.s;
//                 if(ni<0 || ni>=m || nj<0 || nj>=n)continue;
//                 ll extra = (ni+1)*(nj+1);
//                 if(curr_state.s && (i==0 || i==2)){
//                     extra += cost[curr_state.f.f][curr_state.f.s];
//                 }
//                 if(!curr_state.s && (i==1 || i==3)){
//                     extra += cost[curr_state.f.f][curr_state.f.s];
//                 }
//                 if(!vis[ni][nj][np] && dis[ni][nj][np] > curr_cost + extra){ 
//                     dis[ni][nj][np] = curr_cost + extra;
//                     pq.push({-dis[ni][nj][np], {{ni,nj},np}});  // you can use make_pair as well
//                 }
//             }
//             // refuel (self_loop)
//             int ni = curr_state.f.f, nj = curr_state.f.s, np = !curr_state.s;
//             if(!vis[ni][nj][np] && dis[ni][nj][np] > curr_cost + cost[curr_state.f.f][curr_state.f.s]){ 
//                 dis[ni][nj][np] = curr_cost + cost[curr_state.f.f][curr_state.f.s];
//                 pq.push({-dis[ni][nj][np], {{ni,nj},np}});  // you can use make_pair as well
//             }
//         }
//     }
//     long long minCost(int mm, int nn, vector<vector<int>>& penalty) {
//         m = mm; n = nn;
//         cost = penalty;        
//         dijkstra({{0,0},1});
//         return min(dis[m-1][n-1][0], dis[m-1][n-1][1]);
//     }
// }