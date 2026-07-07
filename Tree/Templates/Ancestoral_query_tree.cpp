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

// Q. For each node we need to find  min(abs(value[node]- value[y])) where y is the ancestor of the node
// DFS for ancestoral properties and we can find shortest dis too with dfs. SO, we don't use bfs on trees.
// Thinking: If we want to find smth from ancestors for curr node -
// think of having a number line of ancestors or their values thrn place the curr node or it's value then make logic from number line mimic into current problem
// for example - if we want to fidn the max diff b/w node and ancestors just maintain min and max bc it will farthest from any of both to give ans.
// for exnaple - for each node find the kth smallest node or kth max node from ancestors inclding it so maintain segment tree or any d.s suitable or find mode and median. 
// any d.s. which supports insert and remove.

int ans[100100];
int val[100100];
vector<vector<int>> g;
multiset<int> mt;

void insert(int x){
    mt.insert(x);
}
void remove(int x){
    mt.erase(mt.find(x));
}
int query(int x){
    // this query can change depending upon what type of property we need to maintain from ancestors.
    // In this case, we maintaining lower_bound to find closes value to x(every node) to find min abs diff.
    // For any other case, it could, [max, min] || [kth value in sorted order --> segment tree] || [anything else]
    int ans = 1e9;
    auto it = mt.lower_bound(x);
    if(it!=mt.end()){
        ans = min(ans, abs(*it-x));
    }
    if(it!=mt.begin()){
        it--;
        ans = min(ans, abs(*it-x));
    }
    return ans;
}

void dfs(int node, int parent){
    ans[node] = query(val[node]);
    insert(val[node]);
    for(auto v: g[node]){
        if(v!=parent){
            dfs(v, node);
        }
    }
    remove(val[node]);
}

void solve()
{
    int root = 1;
    dfs(root, 0);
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