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

int N,K;
vector<int> arr;

void solve()
{
    cin>>N>>K;
    arr.resize(N);
    for(int i=0;i<N;i++){
        cin>>arr[i];
    }
    sort(ALL(arr));
    set<int> s;
    for(int i=0;i<N;i++){
        int l = i;
        int r = (N-1)-i;
        // cout<<i<<endl;
        for(int x=0;x<=K;x++){
            int lr = l-x;
            int rr = r-(K-x);
            // cout<<x<<" "<<l<<" "<<r<<endl;
            // cout<<lr<<" "<<rr<<endl;
            if(lr>=0 && rr>=0 && abs(lr-rr)==0){
                // cout<<"took"<<endl;
                s.insert(arr[i]);
            }
            // cout<<"-----"<<endl;
        }
    }
    // cout<<"ans:";
    for(auto v:s){
        cout<<v<<" ";
    }
    cout<<endl;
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