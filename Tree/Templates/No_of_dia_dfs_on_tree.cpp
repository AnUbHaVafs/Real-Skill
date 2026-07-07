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

void dfs(int node, int parent, int depth, vector<int> adj[], vector<int> &par, vector<int> &dep, int &cnt, int steps)
{
  par[node] = parent;
  dep[node] = depth;
  if (dep[node] == steps)
    cnt++;
  for (auto it : adj[node])
  {
    if (it != parent)
    {
      dfs(it, node, depth + 1, adj, par, dep, cnt, steps);
    }
  }
}

void solve()
{
  int n;
  cin >> n;
  vector<int> adj[n + 1];
  vector<int> par(n + 1);
  vector<int> dep(n + 1);
  if (n == 1)
  {
    cout << 1 << endl;
    return;
  }
  int cnt = 0;
  for (int i = 0; i < n - 1; i++)
  {
    int a, b;
    cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  dfs(1, 0, 0, adj, par, dep, cnt, 0);
  int dia1 = 1;
  for (int i = 2; i <= n; i++)
  {
    if (dep[i] > dep[dia1])
    {
      dia1 = i;
    }
  }
  dfs(dia1, 0, 0, adj, par, dep, cnt, 0);

  int dia2 = 1;
  for (int i = 2; i <= n; i++)
  {
    if (dep[i] > dep[dia2])
    {
      dia2 = i;
    }
  }
  int diameter = dep[dia2];

  ll num = 1;
  if (diameter % 2 == 1)
  {
    // 2 centers
    int center1 = dia2;
    int steps = floor(diameter / 2);
    while (steps--)
    {
      center1 = par[center1];
    }
    int center2 = par[center1];

    steps = floor(diameter / 2);
    cnt = 0;
    dfs(center1, center2, 0, adj, par, dep, cnt, steps);
    num *= (ll)cnt;
    cnt = 0;
    dfs(center2, center1, 0, adj, par, dep, cnt, steps);
    num *= (ll)cnt;
  }
  else
  {
    // only 1 center
    num = 0;
    int center = dia2;
    int steps = diameter / 2;
    while (steps--)
    {
      center = par[center];
    }
    steps = diameter / 2 - 1;

    vector<int> branches;
    for (auto it : adj[center])
    {

      cnt = 0;
      dfs(it, center, 0, adj, par, dep, cnt, steps);
      branches.push_back(cnt);
    }

    int k = branches.size();
    int pref = 0;
    for (int i = 0; i < k; i++)
    {
      num += (ll)(branches[i] * pref);
      pref += (ll)branches[i];
    }
  }
  cout << num << endl;
}

int main()
{
    IOS
    int tt=1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}