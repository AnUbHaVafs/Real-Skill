#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ll n;
    cin >> n;

    vector<pair<ll,int>> factors;

    // factor 2
    if (n % 2 == 0) {
        int cnt = 0;
        while (n % 2 == 0) {
            n /= 2;
            cnt++;
        }
        factors.push_back({2, cnt});
    }

    // odd factors
    for (ll i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            int cnt = 0;
            while (n % i == 0) {
                n /= i;
                cnt++;
            }
            factors.push_back({i, cnt});
        }
    }

    // remaining prime
    if (n > 1)
        factors.push_back({n, 1});

    for (auto &pr : factors) {
        cout << pr.first << "^" << pr.second << " ";
    }
}
