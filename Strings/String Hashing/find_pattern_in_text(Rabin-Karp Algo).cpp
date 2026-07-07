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

ll quickHash(string s, ll p, ll mod){
    ll ans = s[0]-'a'+1; // 1-based index
    for(int i=1;i<s.length();i++){
        ans = (ans*p + (s[i]-'a'+1)) % mod;
    }
    return ans;
}

struct hasher{
    int sz; ll p, mod;
    vector<ll> fHash; // prefix Hash
    vector<ll> pk;
    void init(string s, ll _p, ll _mod){
        p = _p; mod = _mod;
        sz = s.length();
        fHash.resize(sz);
        pk.resize(sz);

        fHash[0] = s[0]-'a'+1; // 1-based index;
        pk[0] = 1;
        for(int i=1; i<s.length(); i++){
            fHash[i] = (fHash[i-1]*p + (s[i]-'a'+1)) % mod;
            pk[i] = (pk[i-1]*p)%mod;
        }
    }

    ll getfHash(int l, int r){ // s[l...r]
        if(l==0)return fHash[r];
        else return (fHash[r] - (fHash[l-1]*(pk[r-l+1])%mod)+mod)%mod; // O(1)
    }

};

void solve()
{
    string text, pattern;
    cin>>text>>pattern;
    ll h = quickHash(pattern,31,999999929);
    hasher textHash; textHash.init(text, 31, 999999929);
    int p = pattern.length();
    for(int i=0;i+p-1<text.length();i++){
        if(h==textHash.getfHash(i,i+p-1)){
            cout<<"Match at: "<<i<<endl;
        }
    }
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