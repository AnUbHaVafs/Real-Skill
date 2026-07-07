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
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

const int MAXN = 100100;
int N;
vector<int> g[MAXN];
int subtreeSize[MAXN];
vector<int> nei[MAXN];

void dfs(int node, int par=1){
    subtreeSize[node]=1;
    for(int v:g[node]){
        if(v!=par){
            dfs(v, node);
            subtreeSize[node] += subtreeSize[v];
            nei[node].pb(subtreeSize[v]);
        }
    }
    // subtreesize from par (rest of the tree)
    nei[node].pb(N - subtreeSize[node]); // remaining check here for 0 value
}

// unpaired partial path frequencies
int ppl[MAXN];
bool ok(int k){
    // unpaired partial path count
    for(int i=1; i<k; i++){
        ppl[i] = 0; // partial path len of i not possible as a base case
    }
    for(int i=1; i<=N; i++){
        int cnt = 0;
        for(int s:nei[i]){
            int partialLen = s%k;
            if(partialLen==0)continue;
            // pair it with rem req size to get k-length path
            if(ppl[k-partialLen]){
                ppl[k-partialLen]--; // paired path len used up
                cnt--;
            }
            else{
                ppl[partialLen]++; // this partial len is avaialble to pair with
                cnt++;
            }
        }
        if(cnt)return false; // if even atleast 1 partial path len is remaining which did sum up to give k-length path at this node return false;
    }
    return true;
}

void solve()
{
    cin>>N;
    for(int i=1; i<=N-1; i++){
        int u, v;
        cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
    }
    dfs(1); // compute subtrees sizes list at each node // precomputation
    for(int k=1; k<N; k++){
        if((N-1)%k!=0){
            cout << "0";
            continue;
        }
        if(ok(k)){
            cout<<"1";
        }
        else{
            cout<<"0";
        }
    }
    cout<<endl;
}

int main()
{
    IOS
    // setIO("deleg");
    int tt = 1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}