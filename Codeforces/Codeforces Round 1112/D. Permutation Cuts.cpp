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

const int N = 1000000;
const int mod = 998244353;

int n;
int a[N + 10], vis[N + 10];
bool pre[N + 10], suf[N + 10];

void solve()
{
    cin>>n;
    for(int i=1;i<n;i++)cin>>a[i];
    a[0] = 0;
    a[n] = 0;

    // a[i]=n is not possible to build a permutation for hence cout<<0 because we need min of left side and right side which cannot be n at most n-1
    for(int i=1;i<n;i++){
        if(a[i]!=n)continue;
        cout<<0<<endl;
        return;
    }

    // build P & S;
    // P: longest non-decreasing array from start
    // S: longest non-decreasing array from end;
    pre[0]=1;
    for(int i=1;i<n;i++) pre[i] = pre[i-1] && a[i]>=a[i-1];
    suf[n]=1;
    for(int i=n-1;i>=1;i--) suf[i] = suf[i+1] && a[i]>=a[i+1];

    // if cut=i -> means n is placed at i+1 -> biuld left part and right part-> l & r; 
    ll ans=0;
    for(int cut=0;cut<n;cut++){
        if(!pre[cut] || !suf[cut+1])continue; // if sorted property is not followed
        if(cut>0 && cut<n-1 && a[cut] == a[cut+1])continue; // if cut lies in plain plataeu a[cut]!=a[cut+1] not possible 

        vector<int> l,r;
        for(int i=1;i<=cut;i++)l.pb(a[i]);
        for(int i=cut+1;i<n;i++)r.pb(a[i]);
        reverse(ALL(r)); // sorted arr r to do merge sort (combined)
        memset(vis, 0, sizeof(int)*(n+1));

        // Merge Sort Replicated
        int x=0,y=0,used=0;
        ll ways=1;

        while(x!=l.size() || y!=r.size()){
            int w;
            if(x==(int)l.size()) w = r[y++];
            else if(y==(int)r.size()) w = l[x++];
            else if(l[x]<r[y]) w = l[x++];
            else if(l[x]>r[y]) w = r[y++];
            else{
                cout<<0<<endl;
                return;
            }

            // tricky to unerstand 
            // # of elements placed so far unique till i = (i-1) = used;
            if(!vis[w]) vis[w]=1; // first time then forced - 1 way
            else if(w<used) ways = 0; // used elements are 5 and encounter 4 -> not possible since sorted arrry with disticnt elem
            else ways = ways * (w-used)%mod; // choice we have from [1...w] - already used = remaining
            ++used;
        }
        ans+=ways;
    }
    cout<<ans%mod<<endl;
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