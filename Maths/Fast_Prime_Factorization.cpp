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
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

int N;
vector<int> sp;

// Sieve of Eratosthenes = O(N log log N)
// O(Nlog⁡log⁡N) (==SOE)
// Why loglogN ? because each prime p have mulitples count equals = N/p => take N numberator common then => 1/2+1/3+... = loglogn = reciprocal sum of primes
void buildSpArray(){
    sp.resize(N + 1);
    for (int i = 2; i <= N; i++) {
        if (sp[i] == 0) {
            sp[i] = i;

            if (1LL * i * i <= N) {
                for (int j = i * i; j <= N; j += i) { //log⁡log⁡N
                    if (sp[j] == 0)
                        sp[j] = i;
                }
            }
        }
    }
}

// O(logX) per query
vector<int> primeFact1(int x) {
    vector<int> ans;
    while (x > 1) {
        ans.push_back(sp[x]);
        x /= sp[x];
    }
    return ans;
}


// distinct prime factors
vector<int> primeFact2(int x)
{
    vector<int> ans;
    while (x > 1) {
        int p = sp[x];
        ans.push_back(p);

        while (x % p == 0)
            x /= p;
    }
    return ans;
}


void solve()
{
    cin>>N;
    buildSpArray();
    for(int q=2; q<=N; q++){
        int num = q; // random number per query
        vector<int> primeFacts = primeFact2(num);
        cout<<num<<": ";
        for(auto f: primeFacts){
            cout<<f<<", ";
        }
        cout<<endl;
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