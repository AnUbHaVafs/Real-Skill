#include<bits/stdc++.h>
using namespace std;

#define ll long long int
#define LD long double

const int N = 100010;

int inf = 1e9;
int mod = 1e9 + 7;

vector<int> tree[4 * N];
int A[N];

// MERGE SORT TREE

void build(int node, int start, int end) {
    for(int i = start; i <= end; i++) tree[node].push_back(A[i]); // not an optimized way
    sort(tree[node].begin(), tree[node].end()); // no need of extra sort logic we use STL here directly at last line
    if(start == end) return;
    int mid = (start + end) / 2;
    build(2 * node, start, mid);
    build(2 * node + 1, mid + 1, end);
}

int binary(vector<int> &a, int x) {
    int L = 0, R = (int)a.size() - 1;
    int ans = -1;
    while(L <= R) {
        int mid = (L + R) / 2;
        if(a[mid] <= x) {
            ans = mid;
            L = mid + 1;
        }
        else R = mid - 1;
    }
    return ans + 1;
}

int query(int node, int start, int end, int l, int r, int x) {
    if(start > r || end < l) return 0;
    if(start >= l && end <= r) return binary(tree[node], x);
    int mid = (start + end) / 2;
    return query(2 * node, start, mid, l, r, x) + query(2 * node + 1, mid + 1, end, l, r, x);
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int n, q; cin >> n >> q;

    for(int i = 0; i < n; i++) cin >> A[i];

    build(1, 0, n - 1);
    // #_of_eles_less_than_k_in_custom_range + binary search over k
    while(q--) {
        int l, r, k;
        cin >> l >> r >> k;
        l--; r--;
        int L = 0, R = 1e9;
        int ans = -1;
        while(L <= R) {
            int mid = (L + R) / 2;
            if(query(1, 0, n - 1, l, r, mid) >= k) {
                ans = mid;
                R = mid - 1;
            }
            else L = mid + 1;
        }
        assert(ans != -1);
        cout << ans << "\n";
    }

    return 0;
}
