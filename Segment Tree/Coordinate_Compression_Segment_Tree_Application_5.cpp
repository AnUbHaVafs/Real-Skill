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

struct Coordinate_Compress{
    map<ll,ll> compVal; // ordered_map will sort the values in increasing order and then maps to incremental cnt
    vector<int> rev;
    int cnt;
    void add(ll x){
        compVal[x]; // insert 3 -> compVal[3] = 0; even for mulitple same calls
    }
    void build(){
        cnt = 0;
        for(auto &v:compVal){
            rev.emplace_back(v.first);
            v.second = cnt++;
        }
    }
    inline ll getComp(ll x){
        return compVal[x];
    }
    inline ll getOrig(ll i){
        return rev[i];
    }
    ll getPrev(ll x){
        auto it = compVal.upper_bound(x);
        it--; return it->second; // find prefix sum till here to get # of eles <=k(it) in ST
    }
    ll getNext(ll x){
        auto it = compVal.lower_bound(x);
        return it->second;
    }
}CMP;

// We will build the Segment tree on Compress values(indeces/valeus) and then if we want to query anything we will first convert taht pos-> into compressVal with bound checks and then query for that index in ST.

// Or you can directly use below method only
map<int,int> compVal;
void solve()
{
    vector<int> arr = {1,2,3,3,1,1000000};
    for(int i=0;i<arr.size();i++){
        compVal[arr[i]]; // {1->0, 2->0,} // distint values will be set at 0 and once sorted and then marked index/compression values using cnt
    }
    int cnt = 0;
    for(auto &it:compVal){
        it.second=cnt++;
    }

    // we can for to be on safer side we can add -MOD*MOD and +MOD*MOD on both sides in compVal, so that lb and ub doesn't go out of indexes.
}
void solve()
{
    vector<int> arr = {1,2,3,3,1,1000000};
    for(int i=0;i<arr.size();i++){
        CMP.add(arr[i]);
    }
    CMP.add(-MOD*MOD);
    CMP.add(MOD*MOD);
    CMP.build();
    CMP.getNext(5); // if this element is last element, then compressed index (sorted x) will be out of bound // seg fault
    // therefore add -inf, +inf at both the ends.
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