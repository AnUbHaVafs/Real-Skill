#include <bits/stdc++.h>
using namespace std;

int main()
{
    int tt;
    cin >> tt;
    while (tt--)
    {
        int n;
        cin >> n;
        vector<int> v(n);
        for (int i = 0; i < n; i++)
            cin >> v[i];
        sort(v.begin(), v.end());
        int alice = 0, bob = 1;
        bool aliceTurn = true;
        while (alice != n || bob != n)
        {
            int sum = 0;
            int ind = aliceTurn ? alice : bob;
            for (int i = ind; i < n; i++)
            {
                sum += v[i];
                v[i] -= v[ind];
            }
            sort(v.begin(), v.end());
            if (aliceTurn)
                alice += 2;
            else
                bob += 2;
        }
        if (aliceTurn)
            cout << "aliice" << endl;
        else
            cout << "bob" << endl;
    }
    return 0;
}