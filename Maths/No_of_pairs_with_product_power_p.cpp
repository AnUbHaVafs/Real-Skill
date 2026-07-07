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

// Count pairs whose product is a perfect cube (POWER = 3)

void solve()
{
   int n; 
   cin >> n;
   int POWER = 3; // define product power here

   map <ll,int> M;

   ll ans = 0;

   for(int i = 0; i < n; i++) {
      int x; cin >> x;
      ll norm = 1;
      ll tar = 1;
      for(int j = 2; j * j <= x; j++) {
         int cnt = 0;
         while(x % j == 0) {
            x /= j;
            cnt++;
         }
         cnt %= 3;
         for(int k = 0; k < cnt; k++) {
            norm *= j;
         }
         if(cnt) {
            for(int k = 0; k < POWER - cnt; k++) {
               tar *= j;
            }
         }
      }
      if(x > 1) {
         norm *= x;
         tar *= (x * x);
      }
      ans += M[tar];
      M[norm]++;
   }

   cout << ans << "\n";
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