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

struct Manacher{
    vector<int> p; // p[i]: max Pal len if i is center (both odd(at char) and even(at #))

    void run_manacher(string s){
        cout<<s<<endl;
        int n = s.length();
        p.assign(n,1);
        int l=1,r=1;
        for(int i=1; i<n; i++){
            // min corresponding val/len to start with fecthed from left for right
            p[i] = max(0, min(r-i,p[l+r-i]));
            while(i+p[i]<n && i-p[i]>=0 && s[i+p[i]]==s[i-p[i]]){
                p[i]++; // Pal. len extends by 1 for every match found on both sides
            }
            if(i+p[i]>r){ // if new Pal. len best found exceeds curr boundary box then update them such that both l and r are exclusive from superset Palindrome
                r = i+p[i];
                l = i-p[i];
            }

        }

        for(auto v:p){
            cout<<v<<" ";
        }
        cout<<endl;
    }

    void build(string s){
        string t="";
        for(auto v:s){
            t += string("#") + v;
        }
        run_manacher(t+"#");
    }

    // abbabba
    // cen = 2, odd = 1 // ans = 1 (b)
    // cen = 1, odd = 1 // ans = 1 (b)
    // cen = 1, odd = 0 // ans = 4 (abba)
    int getLongest(int cen, int odd){ // cen-index for s
        int pos = 2*cen+1+(!odd); // find corresponding index in # string for cen
        return p[pos]-1; // to find Pal len = p[i]-1
    }

    bool check(int l, int r){
        if((r-l+1)<=getLongest((l+r)/2, l%2==r%2)){ // if parity is same then pal len = odd (2,4 => len=3) else even
            return 1;
        }
        else return 0;
    }
}m;

void solve()
{
    string s="babbabbabc";
    m.build(s);
    cout<<m.getLongest(2,0)<<endl; // babbab
    cout<<m.check(0,5)<<endl; // babbab // 1
    cout<<m.check(0,6)<<endl; // babbabb  // 0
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