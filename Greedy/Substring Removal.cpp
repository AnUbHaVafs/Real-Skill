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

string s;
// x->ab
// y->ba
ll maxPointsAfterRemoval(string subs, int x){
    stack<char> st;
    int n = s.length();
    ll pts = 0;
    for(int i=0; i<n; i++){
        if(st.empty()){
            st.push(s[i]);
            continue;
        }
        if(st.top()==subs[0] && s[i]==subs[1]){
            st.pop();
            pts+=x;
        }
        else st.push(s[i]);
    }
    // get string after removal of s
    string res = "";
    while(!st.empty()){
        res += st.top();
        st.pop();
    }
    reverse(ALL(res));
    s = res;
    return pts;
}

void solve()
{
    string ss;
    int x,y;
    cin>>ss>>x>>y;
    s = ss;
    string s1 = "ab", s2 = "ba";
    ll ans = 0;
    if(x>=y){
        ans += maxPointsAfterRemoval(s1,x);
        ans += maxPointsAfterRemoval(s2,y);
    }
    else{
        ans += maxPointsAfterRemoval(s2, y);
        ans += maxPointsAfterRemoval(s1, x);
    }
    cout<<ans<<endl;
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