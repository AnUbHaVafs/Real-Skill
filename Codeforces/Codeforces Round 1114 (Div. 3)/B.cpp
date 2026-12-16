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

void solve()
{
    int n;
    string s;
    cin>>n;
    cin>>s;

    vector<pair<int,char>> pref(n), suff(n);
    for(int i=0;i<n;i++){
        if(i==0){
            pref[i] = {1,s[i]}; continue;
        }
        if(s[i]==s[i-1]){
            pref[i] = {pref[i-1].f+1,s[i]};
        }
        else{
            pref[i] = {1, s[i]};
        }
    }

    for(int i=n-1;i>=0;i--){
        if(i==n-1){
            suff[i] = {1,s[i]}; continue;
        }
        if(s[i]==s[i+1]){
            suff[i] = {suff[i+1].f+1,s[i]};
        }
        else{
            suff[i] = {1, s[i]};
        }
    }

    int B = 1;
    for(int i=1;i<n;i++) if(s[i]!=s[i-1]) B++;

    int best = B;
    for(int i=1;i<n-1;i++){
        bool single = (pref[i].f == 1 && suff[i].f == 1);
        if(!single) continue;
        if(s[i-1]==s[i+1]) best = min(best, B - 2);
        else best = min(best, B - 1);
    }

    cout<<best<<endl;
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