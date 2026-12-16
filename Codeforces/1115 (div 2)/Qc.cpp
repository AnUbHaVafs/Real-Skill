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

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

int calMinPieces(ll req, vector<ll> &avaiFactors, int currBest) 
{
    ll accumulatedDamage = 0;
    int piecesTakenCount = 0;
    int n = avaiFactors.size();
    for (int i = 0; i < n; i++) {
        if (piecesTakenCount >= currBest) break;
        accumulatedDamage += avaiFactors[i];
        piecesTakenCount++;
        if (accumulatedDamage >= req) return piecesTakenCount;
    }
    
    return currBest;
}

void solve()
{
    int n, m;
    cin >> n >> m;

    vector<ll> rowStabilityIndices(n);
    for (int rowIndex = 0; rowIndex < n; rowIndex++) {
        cin >> rowStabilityIndices[rowIndex];
    }

    vector<vector<ll>> gridDestabilizationFactors(n, vector<ll>(m));
    for (int rowIndex = 0; rowIndex < n; rowIndex++) {
        for (int colIndex = 0; colIndex < m; colIndex++){
            cin >> gridDestabilizationFactors[rowIndex][colIndex];
        }
        sort(gridDestabilizationFactors[rowIndex].rbegin(), gridDestabilizationFactors[rowIndex].rend());
    }

    int minPiecesToRemove = m;
    if (m == 1) 
    {
        cout << 1 << el;
        return;
    }

    vector<ll> v;
    for (int tri = n - 1; tri >= 0; tri--) {
        for (int coli = 0; coli < m - 1; coli++) {
            v.pb(gridDestabilizationFactors[tri][coli]);
        }
        sort(v.rbegin(), v.rend());

        // Keep only top m elements to prevent O(N^2 * M) explosion
        if ((int)v.size() > m) {
            v.resize(m);
        }

        int requiredPiecesForThisRow = calMinPieces(rowStabilityIndices[tri], v, minPiecesToRemove);
        minPiecesToRemove = min(minPiecesToRemove, requiredPiecesForThisRow);
    }
    cout << minPiecesToRemove << el;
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