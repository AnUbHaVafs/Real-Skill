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
        else n+='0';
        n/=2;
    }
    if(bin=="")bin+='0';
    reverse(ALL(bin));
    return bin;
}

// cnt of 1's till x [0...x]
ll sum_of_bits(ll x){
    ll ans = 0;
    ll tot = x+1;
    for(int i=0; i<60; i++){
        ll full = (tot/(1LL<<(i+1)));
        ll left = tot%(1LL<<(i+1));
        ll extra = max(left-(1LL<<i), 0LL);
        ans += full*(1LL<<i) + extra;
    }
    return ans;
}

ll find_kth_one(ll k){
    ll lo = 0, hi = k, ans = -1;
    while(lo<=hi){
        ll mid = (lo+hi)/2;
        if(sum_of_bits(mid)>=k){ // phla numebr jahan pr # of 1's >=k hoga (kth 1 iss num mein lie krega)
            ans = mid;
            hi = mid-1;
        }
        else lo = mid+1;
    }
    return ans;
}

int get_kth_one_pos_in_num(int x, int k){
    int cnt = 0;
    string num = getbitstr(x);
    for(int i=0; i<num.length(); i++){
        if(num[i]=='1'){
            cnt++;
        }
        if(cnt==k){
            return i;
        }
    }
}

ll total_bits_till(ll x){
    ll ans = 0;
    ll len = 1;
    ll num = 1;
    while(num<=x){
        ll sameTill = 2*num-1;
        if(sameTill<=x){
            ans += len * (sameTill - num + 1);
            num = sameTill + 1;
            len++;
        }
        else{
            ans += len*(x-num+1);
            break;
        }
    }
    return ans+1; // +1 for 1 bit in 0.
}

void solve()
{
    ll q;
    cin>>q;
    while(q--){
        ll k;
        cin>>k;
        ll num = find_kth_one(k); // number mil jayega (kth one lie jismein krega)
        cout<<num<<endl;
        ll pos_in_num = k-sum_of_bits(num-1);
        // cout<<pos_in_num<<" index: "<<get_kth_one_pos_in_num(num, pos_in_num)<<endl;
        ll index = get_kth_one_pos_in_num(num, pos_in_num);
        cout<< total_bits_till(num-1) + index <<endl;
    }

    /*
    Explanation
    Input:
        1
        10
        // means find 10th 1 ka index

    Output:
        7
        1 index: 0
        // 7 -> is the number that contains 10th 1
        // 1 index: 0 --> number of 1s in 7 to make it 10th(kth) whose index in 7 is 0
        // ANS = f(num-1) + this index;

    */
}


// void solve()
// {
//     cout<<sum_of_bits(3)<<endl;
//     cout<<sum_of_bits(6)<<endl;
//     cout<<sum_of_bits(7)<<endl; // so k=10th 1 will lie in this num=7.
// }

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