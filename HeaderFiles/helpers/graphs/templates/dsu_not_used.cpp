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

const int N = 100010;

vector<int> graph[N];

class wunionfind {
 public:
  int *id, *sz;
  wunionfind(int n = N) {
    id = new int[n + 1];
    sz = new int[n + 1];
    for (int i = 0; i <= n; i++) {
      id[i] = i;
      sz[i] = 1;
    }
  }
  int root(int idx) {
    int x = idx;
    while (x != id[x]) {
      id[x] = id[id[x]];
      x = id[x];
    }
    return x;
  }
  bool uni(int a, int b) {
    int x = root(a), y = root(b);
    if (sz[x] < sz[y]) {
      swap(x, y);
    }
    if (x != y) {
      id[y] = x;
      sz[x] += sz[y];
      sz[y] = 0;
      return false;
    }
    return true;
  }
  bool check(int a, int b) { return (root(a) == root(b)); }
};

signed main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  int n, m;
  cin >> n >> m;

  wunionfind uf(n + 1);

  pair<int, pair<int, int>> E[m];

  for (int i = 0; i < m; i++) {
    int a, b, c;
    cin >> a >> b >> c;
    E[i].first = c;
    E[i].second.first = b;
    E[i].second.second = a;
  }

  sort(E, E + m);

  ll cost = 0;
  int cnt = 0;

  for (int i = 0; i < m; i++) {
    int a = E[i].second.first;
    int b = E[i].second.second;
    if (uf.root(a) != uf.root(b)) {
      cost += E[i].first;
      uf.uni(a, b);
      cnt++;
    }
  }

  if (cnt == n - 1)
    cout << cost << "\n";
  else
    cout << "IMPOSSIBLE\n";
}