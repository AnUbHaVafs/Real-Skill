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
    int n; ll p, mod;
    vector<ll> fHash, revHash; // prefix Hash // suffix Hash
    vector<ll> pk;
    void init(string s, ll _p, ll _mod){
        p = _p; mod = _mod;
        n = s.length();
        fHash.resize(n);
        revHash.resize(n);
        pk.resize(n);

        fHash[0] = s[0]-'a'+1; // 1-based index encoding [a-1, b-2,...,z-26]
        pk[0] = 1;
        for(int i=1; i<s.length(); i++){
            fHash[i] = (fHash[i-1]*p + (s[i]-'a'+1)) % mod;
            pk[i] = (pk[i-1]*p)%mod;
        }
        revHash[n-1] = s[n-1]-'a'+1; // 1-based index encoding
        for(int i=n-2;i>=0;i--){
            revHash[i] = (revHash[i+1]*p + (s[i]-'a'+1))%mod;
        }
    }

    ll getfHash(int l, int r){ // s[l...r]
        if(l==0)return fHash[r];
        else return (fHash[r] - (fHash[l-1]*(pk[r-l+1])%mod)+mod)%mod; // O(1)
    }

    ll getrevHash(int l, int r){
        if(r==n-1)return revHash[l];
        else return (revHash[l] - (((revHash[r+1]*pk[r-l+1])%mod)+mod))%mod; // O(1)
    }

};

string s;
hasher shash1, shash2;
int n;

bool comp(int i, int j){ // logn
    int lo=1,hi=n,ans=0;
    while(lo<=hi){
        int mid = (lo+hi)>>1;
        if((shash1.getfHash(i,i+mid-1)==shash1.getfHash(j,j+mid-1)) && (shash2.getfHash(i,i+mid-1)==shash2.getfHash(j,j+mid-1))){
            ans = mid;
            lo = mid+1;
        }
        else{
            hi = mid-1;
        }
    }
    if(ans == n) return false;
    return s[i+ans]<s[j+ans];
}

// this will pass even for n<=1e6
void solve()
{
    cin>>s;
    n = s.length();
    s = s+s;
    shash1.init(s,37,999999937);
    shash2.init(s,31,999999929);
    vector<int> final;
    for(int i=0;i<n;i++)final.pb(i);
    sort(ALL(final),comp); // O(nlogn*logn)
    // final[i] - represents starting from this index in merged string s+s this rotation is lexico smallest amongst all of len n
    // or in other words - final[0] - gives index i of original string s from where if we start string of len n with cyclic right rotation we will smallest 
    // lexicographical string and these index are then sorted for same property
    // so, if I want to get sorted list of string of len n -> final[0] -> i1 -> then i1 says if you start from this idex you will get shortes lexico string
    // final[1] -> i2 -> startung from i2 in s gives 2nd most shortest lexico string
    for(auto v:final){
        cout<<s[v];
    }cout<<endl;
    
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