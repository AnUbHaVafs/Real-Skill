#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    // we could have used set here as well {value, -index}

    int k;
    cin >> k;

    // {index, value}
    auto cmp = [](pair<int, int> a, pair<int, int> b) {
        if (a.second == b.second)
            return a.first < b.first;   // larger index gets higher priority
        return a.second > b.second;     // smaller value gets higher priority
    };

    priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> pq(cmp);

    for (int i = 0; i <= min(k, n - 1); i++) {
        pq.push({i, arr[i]});
    }

    int j = 0;
    int m = k + 1;

    while (j < n) {
        while (!pq.empty() && pq.top().first < j)
            pq.pop();

        if (!pq.empty() && arr[j] > pq.top().second) {
            swap(arr[j], arr[pq.top().first]);
            break;
        }

        if (m < n) {
            pq.push({m, arr[m]});
        }

        j++;
        m++;
    }

    for (int x : arr)
        cout << x << " ";

    return 0;
}