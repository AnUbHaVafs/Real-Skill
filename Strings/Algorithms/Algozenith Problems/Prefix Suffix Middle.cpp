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
            cout << arr[i] << "\t"; \
        cout << endl;           \
    } while(0)

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

vector<int> build_kmp(int n, string s){
    vector<int> kmp(n+1); // 1-based

    int i=0, j=-1; kmp[0]=-1; // i->moving ptr. j->jumping ptr.(to find last matching index for curr i else -1)
    while(i<n){ // i is moving on s [0-based]
        while(j!=-1 && s[i]!=s[j]) j=kmp[j]; // same reason as above
        i++;j++;
        kmp[i]=j;
    }
    return kmp;
}

void solve()
{
    int n;
    cin>>n;
    string s;
    cin>>s; // 0-based
    vector<int> kmp1 = build_kmp(n,s);
    string t = s;
    reverse(t.begin(), t.end());
    vector<int> kmp2 = build_kmp(n,t);
    reverse(ALL(kmp2));
    // printArr(kmp1,n+1);
    int k = *max_element(kmp2.begin()+1,kmp2.end()-1);
    if(k>0){
        cout << s.substr(0, k) << '\n';
    }
    else cout<<-1<<'\n';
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