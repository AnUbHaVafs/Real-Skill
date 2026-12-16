#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int n, k;
    cin >> n >> k;

    vector<int> a(n);

    for (int i = 0; i < n; i++)
        cin >> a[i];

    // Stores {value, -index}
    // Rightmost minimum appears first.
    set<pair<int, int>> st;

    // Initial window: [1, k]
    for (int i = 1; i <= min(n - 1, k); i++)
        st.insert({a[i], -i});

    for (int i = 0; i < n; i++)
    {

        if (!st.empty())
        {
            auto it = st.begin();

            int mn = it->first;
            int idx = -it->second;

            if (mn < a[i])
            {
                swap(a[i], a[idx]);
                break;
            }
        }

        // Slide the window

        // Remove i+1
        if (i + 1 < n)
            st.erase({a[i + 1], -(i + 1)});

        // Add i+k+1
        if (i + k + 1 < n)
            st.insert({a[i + k + 1], -(i + k + 1)});
    }

    for (int x : a)
        cout << x << " ";
    cout << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
}