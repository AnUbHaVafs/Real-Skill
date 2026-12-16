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

pii buildCompressedString(string &str, string &compressed){
    int rmz = 0;
    int rmo = 0;

    int i = 0;
    while(i<str.size()){
        int j = i;
        while(j < (int)str.size() && str[j] == str[i])
            j++;

        int len = j - i;
        compressed.pb(str[i]);
        if(str[i] == '0')
            rmz += len - 1;
        else
            rmo += len - 1;

        i = j;
    }
    return {rmz, rmo};
}

int absDiff(int a, int b){
    if(a > b)
        return a - b;
    return b - a;
}

int getMinOperations(string &compressed, int rmZ, int rmO){
    int dlZeroes = rmZ;
    int dlOnes = rmO;
    int ans = dlZeroes + dlOnes;

    int l = 0;
    int r = (int)compressed.size() - 1;

    while(absDiff(dlZeroes, dlOnes) > 1){
        if(l > r)
            return INF;
        char deficient = (dlZeroes > dlOnes) ? '1' : '0';
        if(compressed[l] == deficient){
            if(deficient == '0')
                dlZeroes++;
            else
                dlOnes++;
            l++;
        }
        else if(compressed[r] == deficient){
            if(deficient == '0')
                dlZeroes++;
            else
                dlOnes++;
            r--;
        }
        else{

            char forced = compressed[l];
            if(forced == '0')
                dlZeroes++;
            else
                dlOnes++;
            l++;
        }
        ans++;
    }

    return ans;
}

void solve()
{
    int n;
    cin >> n;
    string str;
    cin >> str;

    string compressed;
    pii need = buildCompressedString(str, compressed);

    int ans;
    if(absDiff(need.f, need.s) <= 1)
        ans = need.f + need.s;
    else
        ans = getMinOperations(compressed, need.f, need.s);

    cout << (ans >= INF ? -1 : ans) << el;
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