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
#define el '\n'
#define yes cout << "YES" << el
#define no cout << "NO" << el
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

void setIO(string s){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

vector<int> getDivisors(int x){
    vector<int> divi;
    for (int i = 1; (ll)i * i <= x; i++)
    {
        if (x % i == 0)
        {
            divi.pb(i);
            if (i != x / i) divi.pb(x / i);
        }
    }
    sort(ALL(divi));
    return divi;
}

void solve()
{
    int n, x;
    cin >> n >> x;
    vector<int> arr(n);
    for (auto &v : arr) cin >> v;

    vector<int> divi = getDivisors(x);
    int m = divi.size();

    vector<ll> maxCoins(m, 0);
    for (int i = 0; i < m; i++){
        int d = divi[i];
        ll coinsDivisible = 0;
        for (int j = 0; j < n; j++)
            if (arr[j] % d == 0) coinsDivisible += arr[j];
        maxCoins[i] = coinsDivisible;
    }

    vector<char> presentDivisor(m, 0);
    vector<int> presentList;
    for (int j = 0; j < n; j++){
        int gcd = __gcd(arr[j], x);
        int gi = lower_bound(ALL(divi), gcd) - divi.begin();
        if (!presentDivisor[gi]){
            presentDivisor[gi] = 1;
            presentList.pb(gi);
        }
    }

    vector<char> isReachable(m, 0);
    isReachable[m - 1] = 1;

    for (int di = m - 1; di >= 0; di--){
        if (!isReachable[di]) continue;
        int currDiv = divi[di];
        if (currDiv == 1) continue;
        for (int pi : presentList){
            int currloDiv = divi[pi];
            int gcd = __gcd(currloDiv, currDiv);
            if (gcd > 1 && gcd < currDiv){
                int gi = lower_bound(ALL(divi), gcd) - divi.begin();
                isReachable[gi] = 1;
            }
        }
    }

    ll ans = 0;
    for (int i = 0; i < m; i++){
        if (isReachable[i] && divi[i] >= 2){
            ans = max(ans, maxCoins[i]);
        }
    }
    cout << ans << el;
}

int main()
{
    IOS
    int testCount;
    cin >> testCount;
    while (testCount--)
    {
        solve();
    }
    return 0;
}