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

void solve()
{
    int n,m;
    cin>>n>>m;
    string p,q;
    cin>>p>>q;
    if(n-m!=3){
        cout<<"NO"<<endl;
        return;
    }
    sort(ALL(p));
    sort(ALL(q));
    // cout<<p<<endl;
    // cout<<q<<endl;
    int i=0,j=0;
    vector<bool> mark(n, false);
    while(i<n){
        while(p[i]!=q[j])i++;
        if(i<n){
            mark[i]=1;
            i++;j++;
        }
    }
    string ans="";
    for(int i=0;i<n;i++){
        // cout<<mark[i]<<" ";
        if(!mark[i])ans+=p[i];
    }
    // cout<<el;
    if(ans!="isx")cout<<"NO"<<endl;
    else cout<<"YES"<<endl;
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