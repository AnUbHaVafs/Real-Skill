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

struct student{
    int s,e;
};

struct TopK{
    int k;
    priority_queue<int> pq;
    int ksum;
    void init(int _k){
        k = _k;
        ksum = 0;
    } 
    void insert(int x){
        pq.push(-x);
        ksum+=x;
        if(pq.size()>k){
            int sm = -pq.top();
            pq.pop();
            ksum-=sm;
        }
    }
    int getSum(){
        return ksum;
    }
};

bool comp(const student &a, const student &b){
    return a.e < b.e;
}

void solve()
{
    int n,k;
    cin>>n>>k;
    student arr[n];
    for(int i=0; i<n; i++){
        cin>>arr[i].s>>arr[i].e;
    }
    sort(arr,arr+n,comp);

    TopK mytopk;
    int ans = 0;
    
    mytopk.init(k-1);
    for(int i=n-1;i>=0;i--){
        if(n-i>=k){
            int strenth = mytopk.getSum() + arr[i].s;
            int efficiency = arr[i].e;
            ans = max(ans, strenth*efficiency);
        }
        mytopk.insert(arr[i].s);
    }
    cout<<ans<<endl;
}

int main()
{
    IOS
    int tt = 1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}