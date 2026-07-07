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
            cout << arr[i].f << " " << arr[i].s << endl; \
        cout << endl;           \
    } while(0)

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

void solve(){
    int n;
    cin>>n;
    pii arr1[n], arr2[n];
    int a1[n], a2[n];
    bool ind[n];
    memset(ind, false, sizeof(ind));
    int a;
    for(int i=0;i<n;i++){
        cin>>a;
        arr1[i] = {a,i};
        a1[i] = a;
    }
    for(int i=0;i<n;i++){
        cin>>a;
        arr2[i] = {a,i};
        a2[i] = a;
    }
    sort(arr1, arr1+n);
    sort(arr2, arr2+n);
    reverse(arr1, arr1+n);
    reverse(arr2, arr2+n);
    // printArr(arr1,n);
    // printArr(arr2,n);
    int i=0,j=0;
    bool p1 = true;
    ll s1 = 0, s2 = 0;
    // cout<<"game start:"<<endl;
    while(true){
        // cout<<i<<" "<<j<<endl;
        if(p1){
            // cout<<"p1: "<<p1<<endl;
        }
        // else cout<<"p2: "<<!p1<<endl;
        while(i<n && ind[arr1[i].s]){
            i++;
            if(i>=n)break;
        }
        while(j<n && ind[arr2[j].s]){
            j++;
            if(j>=n)break;
        }
        if(p1 && i>=n)break;
        if(!p1 && j>=n)break;
        if(p1){
            if(arr1[i].f>arr2[j].f){
                // cout<<"player took from i: "<<i<<endl;
                s1 += arr1[i].f;
                ind[arr1[i].s] = true;
                i++;
            }
            else{
                // cout<<"player took from j: "<<j<<endl;
                s1 += a1[arr2[j].s];
                ind[arr2[j].s] = true;
                // j++;
            }
            p1 = false;
        }
        else{
            if(arr2[j].f>arr1[i].f){
                // cout<<"player took from j: "<<j<<endl;
                s2 += arr2[j].f;
                ind[arr2[j].s] = true;
                j++;
            }
            else{
                // cout<<"player took from i: "<<i<<endl;
                s2 += a2[arr1[j].s];
                ind[arr1[i].s] = true;
                // i++;
            }
            p1 = true;
        }
        // cout<<i << " " << s1 << endl;
        // cout<<j << " " << s2 << endl;
    }
    if(p1){
        if(i<n)s1+=arr1[i].f;
        if(j<n)s1+=arr2[j].f;
    }
    if(!p1){
        if(i<n)s2+=arr1[i].f;
        if(j<n)s2+=arr2[j].f;
    }
    // cout<<"game ends"<<endl;
    // cout<<s1<<" "<<s2<<endl;
    ll diff = s1-s2;
    if(diff>0){
        cout<<"Alice";
    }
    else if(diff<0){
        cout<<"Bob";
    }
    else{
        cout<<"Tie";
    }
    cout<<endl;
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