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
void solve()
{
    // int n,L;
    // cin>>n>>L;
    // map<int,pii> events; // event->{x-># of start,y-># of end}
    // for(int i=0;i<n;i++){
    //     int l,r;
    //     cin>>l>>r;
    //     events[l] = {events[l].f+1,events[l].s};
    //     events[r] = {events[r].f,events[r].s+1};
    // }
    // int nn = events.size();
    // vector<int> pref_e(nn,0), suff_l(nn,0);
    // int i=0;
    // for(auto e: events){
    //     pref_e[i] += (i>0 ? pref_e[i-1] : 0) + e.s.s;
    //     i++;
    // }
    // i = nn-1;
    // for(auto it=events.rbegin(); it!=events.rend();it++){
    //     suff_l[i] += (i < nn-1 ? suff_l[i + 1] : 0) + it->s.f;
    //     i--;
    // }
    // // for(int i=0;i<nn;i++){
    // //     cout<<pref_e[i]<<" ";
    // // }cout<<endl;
    // // for(int i=0;i<nn;i++){
    // //     cout<<suff_l[i]<<" ";
    // // }cout<<endl;

    // int ans = 0;
    // for(int i=0;i<nn-1;i++){
    //     ans = max(ans, pref_e[i] + suff_l[i+1]);
    // }
    // cout<<ans+1<<endl;

    int n,L;
    cin>>n>>L;
    map<int,int> events;
    for(int i=0;i<n;i++){
        int l,r;
        cin>>l>>r;
        events[l]+=1;
        events[r]-=1;
    }
    int cnt=0;
    int ans = 0;
    for(auto e:events){
        cnt+=e.s;
        if(cnt==0)continue;
        ans = max(ans, n-cnt);
    }
    cout<<ans+1<<endl;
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