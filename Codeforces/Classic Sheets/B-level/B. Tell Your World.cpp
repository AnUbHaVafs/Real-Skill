// #include <bits/stdc++.h>
// using namespace std;
// using ll = long long;
// #define pii pair<ll, ll>
// #define pb push_back
// #define f first
// #define s second

// int n;

// void solve()
// {
//     cin >> n;
//     vector<pii> pts(n); // FIX 1: 0-indexed storage, size n (not n+1 accessed as 1..n)
//     for (int i = 0; i < n; i++)
//     {
//         ll x;
//         cin >> x;
//         pts[i] = {i + 1, x}; // store (original index, y-value)
//     }

//     for (int i = 0; i < n; i++)
//     {                                // FIX 1: loop 0..n-1
//         map<pair<ll, ll>, int> freq; // (dy,dx) -> count
//         int maxFreq = 0;
//         ll my = 0, mx = 0;

//         for (int j = 0; j < n; j++)
//         {
//             if (i == j)
//                 continue;
//             ll dy = pts[j].s - pts[i].s;
//             ll dx = pts[j].f - pts[i].f;
//             ll g = __gcd(llabs(dx), llabs(dy)); // FIX 2: compute gcd ONCE, before dividing
//             if (g == 0)
//                 g = 1; // safety (shouldn't happen since dx != 0 always here)
//             dy /= g;
//             dx /= g;
//             if (dx < 0)
//             {
//                 dx = -dx;
//                 dy = -dy;
//             } // normalize direction sign

//             freq[{dy, dx}]++;
//             if (freq[{dy, dx}] > maxFreq)
//             {
//                 maxFreq = freq[{dy, dx}];
//                 my = dy;
//                 mx = dx;
//             }
//         }

//         if (maxFreq >= (n - 1) / 2)
//         { // (kept your threshold idea; see note below)
//             vector<pii> others;
//             for (int j = 0; j < n; j++)
//             {
//                 if (i == j)
//                     continue; // FIX 3: skip self, avoid div-by-zero
//                 ll dy = pts[j].s - pts[i].s;
//                 ll dx = pts[j].f - pts[i].f;
//                 ll g = __gcd(llabs(dx), llabs(dy));
//                 dy /= g;
//                 dx /= g;
//                 if (dx < 0)
//                 {
//                     dx = -dx;
//                     dy = -dy;
//                 }
//                 if (dx == mx && dy == my)
//                     continue; // on the majority line
//                 others.pb(pts[j]);
//             }

//             int m = others.size();
//             if (m == 0)
//                 continue; // FIX 6: only one line found so far, try next i
//             if (m == 1)
//             {
//                 cout << "Yes\n"; // FIX 4: removed debug prints
//                 return;
//             }

//             bool ok = true;
//             ll cy = 0, cx = 0;
//             for (int k = 1; k < m; k++)
//             {
//                 ll dy = others[k].s - others[k - 1].s;
//                 ll dx = others[k].f - others[k - 1].f;
//                 ll g = __gcd(llabs(dx), llabs(dy));
//                 dy /= g;
//                 dx /= g;
//                 if (dx < 0)
//                 {
//                     dx = -dx;
//                     dy = -dy;
//                 }
//                 if (k == 1)
//                 {
//                     cy = dy;
//                     cx = dx;
//                 }
//                 else if (dy != cy || dx != cx)
//                 {
//                     ok = false;
//                     break;
//                 }
//             }
//             // FIX 5: must ALSO check others' slope matches the major line's slope (parallel requirement)
//             if (ok && cy == my && cx == mx)
//             {
//                 cout << "Yes\n";
//                 return;
//             }
//         }
//     }
//     cout << "No\n"; // FIX 6: explicit fallback, guaranteed to print something
// }

// int main()
// {
//     ios::sync_with_stdio(0);
//     cin.tie(0);
//     solve();
//     return 0;
// }

// above is O(n^2)
// below is O(n)

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n;
vector<ll> y; // y[1..n]

// Check: can ALL points be split into two parallel lines,
// one of them passing through (x0,y0) with direction (dx,dy)?
bool check(ll x0, ll y0, ll dx, ll dy) {
    vector<int> B; // points NOT on the first line
    for (int i = 1; i <= n; i++) {
        ll xi = i, yi = y[i];
        // point (xi,yi) is on the line through (x0,y0) with slope dy/dx
        // iff (yi - y0) * dx == (xi - x0) * dy   (cross product = 0)
        if ((yi - y0) * dx == (xi - x0) * dy) continue; // lies on line A
        B.push_back(i);
    }

    if (B.empty()) return false; // everything on one line -> invalid, need two lines

    // Now check B lies on ONE line, with the SAME slope (dx,dy) -> parallel
    ll bx0 = B[0], by0 = y[B[0]];
    for (int idx : B) {
        ll xi = idx, yi = y[idx];
        if ((yi - by0) * dx != (xi - bx0) * dy) return false;
    }
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    y.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> y[i];

    // Only 3 points needed to generate all candidate slopes
    // (by pigeonhole, at least 2 of first 3 points share a line)
    int p1 = 1, p2 = 2, p3 = 3;

    vector<array<ll,4>> candidates = {
        {(ll)p1, y[p1], (ll)(p2 - p1), y[p2] - y[p1]}, // slope from (P1,P2)
        {(ll)p1, y[p1], (ll)(p3 - p1), y[p3] - y[p1]}, // slope from (P1,P3)
        {(ll)p2, y[p2], (ll)(p3 - p2), y[p3] - y[p2]}  // slope from (P2,P3)
    };

    for (auto &c : candidates) {
        if (check(c[0], c[1], c[2], c[3])) {
            cout << "Yes\n";
            return 0;
        }
    }

    cout << "No\n";
    return 0;
}