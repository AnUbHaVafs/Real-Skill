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
#define el '\n'
#define yes cout << "YES" << el
#define no cout << "NO" << el
#define two(X) (1<<(X))
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
#define printArr(arr, n)        \
    do {                        \
        for(int i = 0; i < n; i++) \
            cout << arr[i] << " "; \
        cout << endl;           \
    } while(0)

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

using event = pair<pii,pii>;

void solve()
{
    int n,q;
    cin>>n>>q;

    vector<event> events;
    for(int i=0;i<q;i++){
        int st,k,d;
        cin>>st>>k>>d;
        events.pb({{st,0},{k,i}});
        events.pb({{st+d-1,1},{k,i}});
    }
    sort(ALL(events));

    set<int> s;
    for(int i=1;i<=n;i++)s.insert(i);
    vector<vector<int>> occuServers(q);
    vector<int> ans;

    for(auto e:events){
        // cout<<e.f.f<<" ";
        // cout<<e.f.s<<" ";
        // cout<<e.s.f<<" ";
        // cout<<e.s.s<<endl;
        int k = e.s.f;
        if(e.f.s==0){
            if(s.size()>=k){
                // assign k servers to id=e.s.s v[id].pb
                int cnt=0, sum=0;
                for(auto it:s){
                    occuServers[e.s.s].pb(it);
                    sum+=it;
                    cnt++;
                    if(cnt==k)break;
                }
                ans.pb(sum);
                for (auto servers : occuServers[e.s.s]){
                    s.erase(servers);
                }
            }
            else{
                ans.pb(-1);
            }
        }
        else{
            for(auto servers : occuServers[e.s.s]){
                s.insert(servers);
            }
            occuServers[e.s.s].clear();
        }
    }

    for(auto x:ans){
        cout<<x<<endl;
    }

}

int main()
{
    IOS
    int tt=1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}