#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, 0, sizeof(p))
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

void solve()
{
    int n,k;
    cin>>n>>k;
    int arr[n], pref[n];
    bool zero=false;
    for(int i=0; i<n; i++){
        cin>>arr[i];
        if(arr[i]==0)zero=true;
    }
    if(k==0){
        if(zero){
            cout << -1 << endl;
        }
        else cout<<0<<endl;
        return;
    }
    SET(pref);
    int l=0, r=k-1;
    int ans = 0;
    while(l<=n-k){
        if(l>0){
            pref[l]+=pref[l-1];
        }
        int curr = (pref[l]%2==0) ? arr[l] : 1-arr[l];
        if(curr!=1){
            pref[l]++;
            if(r+1<n){
                pref[r+1]--;
            }
            ans++;
        }
        l++,r++;
    }
    int off = 0;
    // cout<<r<<endl;
    for(int i=l; i<r; i++){
        if(i>0){
            pref[i]+=pref[i-1];
        }
        int curr = (pref[i]%2==0) ? arr[i] : 1-arr[i];
        if(curr==0){
            off++;
            break;
        }
    }
    if(off==0){
        cout<<ans<<endl;
    }
    else{
        cout<<-1<<endl;
    }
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