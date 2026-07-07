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

int n, m;
vector<vector<array<int, 2>>> adj;

void solve()
{
    cin >> n >> m;
	adj.assign(n + 1, vector<array<int, 2>>());
	for (int i = 0; i < m; i++) {
		int u, v;
		cin >> u >> v;
		adj[u].push_back({v, 0}); // normal edge having weight 0.
		adj[v].push_back({u, 1}); // reverse edge having weight 1.
	}
	deque<int> dq;
	vector<int> dist(n + 1, 1e9);
	dist[1] = 0;
	dq.push_front(1);
	while (!dq.empty()) {
		auto v = dq.front();
		dq.pop_front();
		for (auto x : adj[v]) {
			if (dist[x[0]] > dist[v] + x[1]) {
				dist[x[0]] = dist[v] + x[1];
				if (x[1])dq.push_back(x[0]);
				else dq.push_front(x[0]);
			}
		}
	}
	if (dist[n] == 1e9)cout << -1<<endl;
	else cout << dist[n]<<endl;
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

