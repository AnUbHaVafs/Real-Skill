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

int maxDia = 0;
ll cntCorrNodes = 0;

void update(int len, ll cnt){
    if(len>maxDia){
        maxDia = len;
        cntCorrNodes = cnt;
    }
    else if(len == maxDia){
        cntCorrNodes += cnt;
    }
}

int N;
vector<int> g[200010];

pii dfs(int node, int parent){
    vector<pii> len; // pair<bestDiaLen, corresponding Nodes> [corresponding Nodes == no. of Dia's]

    for(auto it: g[node]){
        if(it!=parent){
            pii childNode = dfs(it, node);
            len.pb(childNode);
        }
    }
    int bestDia = 0, corrCnt = 0;
    if(len.empty()){
        update(1, 1);
    }
    else if(len.size()==1){
        update(len[0].f + 1, len[0].s);
    }
    else{
        // descending order
        sort(len.begin(), len.end(), [&](const pii A, const pii B){
            return A.f > B.f;
        });
        if(len[0].f == len[1].f){
            int dia = len[0].first + len[1].first + 1;
            ll cnt = 0;
            ll sqSum = 0; // a = bestDepthCnt, b = secondBestDepthCnt
            for(auto it: len){
                if(it.f == len[0].f){
                    cnt += it.s;
                    sqSum += 1LL * it.s * it.s; // TODO -> how this works
                }
            }
            cnt = cnt * cnt - sqSum; cnt /= 2;
            update(dia, cnt);
        }
        else if(len[0].f != len[1].f){
            int dia = len[0].first + len[1].first + 1;
            int a = 0, b = 0;
            for(auto it: len){
                if(it.f==len[0].f){
                    a += it.s;
                }
                else if(it.f == len[1].f){
                    b += it.s;
                }
            }
            ll cnt = a * b;
            update(dia, cnt);
        }
    }
    int maxi = 0, maxi_cnt = 1;
    for(auto it : len) {
        if(it.first > maxi) {
            maxi = it.first;
            maxi_cnt = it.second;
        }
        else if(it.first == maxi) {
            maxi_cnt += it.second;
        }
    }
    return {maxi + 1, maxi_cnt};
}

void solve()
{
    cin>>N;
    if(N==1){
        cout<<1;
        return;
    }
    // g.clear();
    // g.resize(N);
    for(int i=0; i<N-1; i++){
        int a,b;
        cin>>a>>b;
        g[a].pb(b);
        g[b].pb(a);
    }

    dfs(1,-1);
    cout << cntCorrNodes << endl;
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