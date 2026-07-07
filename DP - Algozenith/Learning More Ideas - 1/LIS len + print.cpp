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

// Concept Used: After generating incremental siolutions and comparing partial solutions and coming to observation :
// that:for fixed len -> keep only lowest element ending at that len
// that:for fixed index(el) -> keep only higesht LIS ending at that ele.
// for printing: we need to determine that bramch of tree that causes max LIS to be reached.
// go from last len to 0 and pudh the inserted at accordingly pls look below

// For longest bitonic subs (found LIS len from start and LIS len from end , iterate and max ans for lis_front[i]+lis_back[i])

int lengthOfLIS(vector<int>& nums) {
    int n = nums.size();
    vector<int> lis;
    int insertedAt[n];
    for(int i=0;i<n;i++){
        if(lis.empty() || lis.back()<nums[i]){
            lis.push_back(nums[i]);
            insertedAt[i] = lis.size();
        }
        else{
            auto it = lower_bound(lis.begin(), lis.end(), nums[i]);
            *it = nums[i];
            insertedAt[i] = it-lis.begin()+1;
        }
    }
    vector<int>final_lis;
    int currLen = lis.size();
    for(int i=n-1; i>=0; i--){
        if(insertedAt[i] == currLen){
            final_lis.push_back(nums[i]);
            currLen--;
        }
    }
    reverse(final_lis.begin(), final_lis.end());
    for(auto v: final_lis){
        cout<<v<<" ";
    }
    return lis.size();
}

void solve()
{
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
    