#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// # of divisors = 2*sqrt(N).
int main() {
    ll n;
    cin >> n;

    vector<ll> divisors;

    for (ll i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            divisors.push_back(i);
            if (i != n / i)
                divisors.push_back(n / i);
        }
    }

    sort(divisors.begin(), divisors.end());

    for (ll d : divisors)
        cout << d << " ";
}
