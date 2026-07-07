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

// Including l and r (endpoints)

void solve()
{
    int n;
    cin>>n;
    vector<pii> events;
    for(int i=0;i<n;i++){
        int l,r;
        cin>>l>>r;
        events.pb({l,+1});
        events.pb({r,-1});
    }
    sort(ALL(events));
    int cnt = 0; // property of sweep-line
    int ans1 = 0, ans2 = 0;
    for(int i=0;i<events.size()-1;i++){
        cnt += events[i].s;
        // union
        if(cnt>0){
            ans1 += events[i+1].f-events[i].f; // finding the len of union 
        }
        // intersection
        if(cnt>=n){
            ans2 += events[i+1].f-events[i].f;
        }
    }
    cout<<"Union len: "<<ans1<<endl;
    cout<<"Intersecting len: "<<ans2<<endl;

    // get union segments
    cnt = 0; // property of sweep-line
    int start = -1, end = -1;
    vector<pii> union_segments;
    for(int i=0;i<events.size();i++){
        cnt += events[i].s;
        // union
        if(cnt>0){
            if(start==-1){
                start = events[i].f;
                end = events[i+1].f;
            }
            else{
                end = events[i+1].f;
            }
        }
        else if(cnt==0){
            if(start!=-1 && end!=-1){
                union_segments.pb({start,end});
                start=-1,end=-1;
            }            
        }
    }
    cout<<"union segments:"<<endl;
    for(auto useg: union_segments){
        cout<<useg.f<<" "<<useg.s<<endl;
    }

    // get intersection segments
    cnt = 0; // property of sweep-line
    start = -1, end = -1; // only one intersection segment is possible (if exists)
    for(int i=0;i<events.size()-1;i++){
        cnt += events[i].s;
        if(cnt==n){
            start = events[i].f;
            end = events[i+1].f;
        }
    }
    cout<<"intersection segments:"<<endl;
    cout<<start<<" "<<end<<endl;

    // intersection can be found easily in O(n) using {maxl, minr}
    // if(maxl>minr)->-1
    // else range is [maxl-minr].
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