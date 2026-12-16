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

void setIO(string name)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((name + ".in").c_str(), "r", stdin);
    freopen((name + ".out").c_str(), "w", stdout);
}

void solve()
{
    int n, k;
    string s;
    cin>>n>>k>>s;
    
    vector<int> validDels(n+1, 0);
    int remOpens=0, closedOnes=0, best = 1;
    for(int ind=0; ind<n; ind++){
        if(s[ind] == ')'){
            remOpens--;
            closedOnes++;
            continue;
        }

        bool isValidInd = (ind+1<n && s[ind+1]==')');
        if(isValidInd){
            // find valid j<i such that closedOnes<=k
            int iValid = lower_bound(validDels.begin(), validDels.begin() + remOpens,
                                      closedOnes-k) - validDels.begin();
            int validLen = (remOpens-iValid)+1;
            best = max(best, validLen);
            // prefix [0...i] poora valid hai
            if(closedOnes<=k){
                int maxFromStart = k+remOpens+1;
                best = max(best, min(maxFromStart, n/2));
            }
        }
        validDels[remOpens] = closedOnes;
        remOpens++;
    }
    cout <<best<<endl;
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