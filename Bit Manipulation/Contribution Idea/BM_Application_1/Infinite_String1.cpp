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

string getbitstr(int n){
    string bin = "";
    while(n){
        if(n%2)bin+='1';
        else bin+='0';
        n/=2;
    }
    if(bin=="")bin+='0';
    reverse(ALL(bin));
    return bin;
}

// Q<=10^5 & K<=10^5

void solve()
{
    string s = "";
    int curr_num = 0;
    int cnt_one = 0;

    // pre-computation
    while(cnt_one<=100100){ // store binary rep. of numbers in s until we find 100100th 1.
        string bin_num = getbitstr(curr_num);
        int new_ones = 0;
        for(auto v: bin_num){
            if(v=='1')new_ones++;
        }

        // cout<<curr_num<<" "<<bin_num<<" "<<new_ones<<'\n';

        s += bin_num;
        cnt_one += new_ones;
        curr_num++;
    }
    // cout<<curr_num<<endl;
    // cout<<s<<endl;

    // store the indexes of all 1s in vector v
    vector<int> pos1;
    for(int i=0;i<s.length();i++){
        if(s[i]=='1'){
            pos1.pb(i);
        }
    }

    int q;
    cin>>q;
    while(q--){
        int k;
        cin>>k;
        cout<<pos1[k-1]<<"\n"; // 1st one index would be stored at pos1 index 0 & so on.
    }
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