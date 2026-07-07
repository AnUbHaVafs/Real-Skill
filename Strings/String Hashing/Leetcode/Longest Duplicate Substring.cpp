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

/*
  rolling hash concept
   1. longest common substring using string hashing, and binary search over length
   2. search indices where a particular pattern occurs. // rabin - karp - algo.
   3. print an array in ascending order of lexicographically samllest cyclic shift.
   4. given a string check if a substring [l, r] is pallindrome (use double hasher to get higher probablity of correct answer).
*/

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
        ll ans = (fHash[r] - fHash[l-1]*(pk[r-l+1]))%mod;
        return (ans+mod)%mod; // O(1)
    }

    ll getrevHash(int l, int r){
        if(r==n-1)return revHash[l];
        ll ans = (revHash[l] - revHash[r+1]*pk[r-l+1])%mod;
        return (ans+mod)%mod; // O(1)
    }

};

struct double_hash{
    hasher a,b;
    void init(string s){
        a.init(s,37,999999937);
        b.init(s,31,999999929);
    }
    pair<long,long> getfHash(int l, int r){
        return {a.getfHash(l,r),b.getfHash(l,r)};
    }
    pair<long,long> getrevHash(int l, int r){
        return {a.getrevHash(l,r),b.getrevHash(l,r)};
    }
    bool is_palindrome(int l, int r){
        return getfHash(l,r)==getrevHash(l,r);
    }
};

int n;
string s1;
double_hash shash;

bool check(int x){
    set<pair<ll,ll>> s;
    for(int st=0;st+x<=n;st++){
        if(s.find(shash.getfHash(st,st+x-1))!=s.end()){
            return 1;
        }
        s.insert(shash.getfHash(st, st+x-1));
    }
    return 0;
}

string printLDS(int x){
    set<pair<ll,ll>> s;
    for(int st=0;st+x<=n;st++){
        if(s.find(shash.getfHash(st,st+x-1))!=s.end()){
            return s1.substr(st,x);
        }
        s.insert(shash.getfHash(st, st+x-1));
    }
    return 0;
}

void solve()
{
    cin>>s1;
    shash.init(s1);
    n = s1.length();
    int lo = 1, hi = n-1, ans = 0;
    while(lo<=hi){
        int mid = (lo+hi)>>1;
        if(check(mid)==1){
            ans = mid;
            lo = mid+1;
        }
        else{
            hi = mid-1;
        }
    }
    if(!ans){
        cout<<""<<endl;
    }
    else{
        cout<<printLDS(ans)<<endl;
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