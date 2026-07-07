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
#define two(X) (1 << (X))
#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LLINF = 1e18;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
#define printArr(arr, n)            \
    do                              \
    {                               \
        for (int i = 0; i < n; i++) \
            cout << arr[i] << " ";  \
        cout << endl;               \
    } while (0)

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

void solve()
{
    int n,c;
    cin>>n>>c;
    int a[n],b[n];
    for(int i=0;i<n;i++){cin>>a[i];}
    for(int i=0;i<n;i++){cin>>b[i];}

    // only sub
    int ans1 = 0;
    for(int i=0;i<n;i++){
        ans1+=abs(a[i]-b[i]);
        if(b[i]>a[i]){
            ans1 = -INF;
            break;
        }
    }
    // cout<<ans1<<endl;
    // reorder+sub
    int ans2 = 0;
    map<int,int> freq;
    for(auto i:a){
        freq[i]++;
    }
    bool isAdded = false;
    for(int i=0;i<n;i++){
        if(freq[b[i]]){
            ans2 += (isAdded ? 0 : c);
            if(!isAdded){
                isAdded=true;
            }
            freq[b[i]]--;
            if (freq[b[i]] == 0)
                freq.erase(b[i]);
            continue;
        }
        else{
            auto it = freq.upper_bound(b[i]);
            if(it!=freq.end() && it->second>0){
                int val = it->first;
                ans2 += abs(val-b[i]);
                ans2 += (isAdded ? 0 : c);
                if(!isAdded){
                    isAdded=true;
                }
                freq[val]--;
                if (freq[b[i]] == 0)
                    freq.erase(b[i]);
            }
            else{
                // cout<<"issue: "<<b[i]<<endl;
                ans2 = -INF;
                break;
            }
        }
    }
    // cout<<ans2<<endl;
    if(ans1==-INF && ans2==-INF){
        cout<<-1<<endl;
    }
    else if(ans1!=-INF && ans2!=-INF){
        cout<<min(ans1,ans2)<<endl;
    }
    else{
        if(ans1!=-INF){
            cout<<ans1<<endl;
        }
        else cout<<ans2<<endl;
    }
}

int main()
{
    IOS int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}