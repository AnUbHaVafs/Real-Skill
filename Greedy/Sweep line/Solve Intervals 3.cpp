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

#define int ll
using event = pair<pii,pii>;
// {{event, event_type},{metatdata, index}}

void solve()
{
    int n; // n intervals with their values
    cin>>n;
    vector<event> events;
    for(int i=0;i<n;i++){
        int l,r,x;
        cin>>l>>r>>x;
        events.pb({{l,0},{x,i}});
        events.pb({{r,2},{x,i}});
    }
    // offlining queries
    int q;
    cin>>q;
    for(int i=0;i<q;i++){
        int y,k;
        cin>>y>>k;
        events.pb({{y,1},{k,i}});
    }
    sort(ALL(events));
    
    int ans[q];
    multiset<int> mt;
    for(auto e:events){
        if(e.f.s==0){
            mt.insert(e.s.f);
        }
        else if(e.f.s==2){
            mt.erase(mt.find(e.s.f));
        }
        else{
            // int topKSum = 0;
            // int cnt = 0;
            // for(auto it=mt.rbegin();it!=mt.rend();it++){
            //     topKSum += *it;
            //     cnt++;
            //     if(cnt==e.s.f)break;
            // }
            // ans[e.s.s] = topKSum;
            if(mt.empty()){
                ans[e.s.s] = -1;
            }
            else{
                auto it = mt.upper_bound(e.s.f);
                if(it==mt.begin()){
                    ans[e.s.s] = -1;
                    continue;
                }
                it--;
                ans[e.s.s] = *it;
            }
        }
    }
    for(int i=0;i<q;i++){
        cout<<ans[i]<<endl;
    }
}
#undef int ll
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