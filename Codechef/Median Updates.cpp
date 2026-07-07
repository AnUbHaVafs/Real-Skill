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

int n;
string s;

char get_median(int x){
    int cnt_ones = 0;
    int prev = x>0 ? x-1 : n-1;
    int nxt = x==n-1 ? 0 : x+1;
    if(s[prev]-'0'==1)cnt_ones++; 
    if(s[nxt]-'0'==1)cnt_ones++; 
    if(s[x]-'0'==1)cnt_ones++;
    return cnt_ones>1 ? '1' : '0';
}

void solve()
{
    cin>>n;
    cin>>s;
    vector<char> t(n);
    int ans = -1;
    for(int i=0;i<n;i++){
        t[i] = get_median(i);
        if(i!=0 && t[i]==t[i-1]){
            ans = i;
            break;
        }
    }
    cout<<ans<<endl;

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