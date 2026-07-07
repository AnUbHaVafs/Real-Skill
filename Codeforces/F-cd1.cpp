#include <iostream>
using namespace std;

void solve()
{
    int t;
    cin >> t; // number of test cases
    while (t--)
    {
        long long n, x;
        cin >> n >> x;

        if (x == 0)
        {
            if (n == 1)
            {
                cout << -1 << endl; // Impossible to get XOR 0 with 1 element
            }
            else
            {
                cout << 2 << endl; // We can use [1, 1], sum is 2
            }
        }
        else
        {
            if (n == 1)
            {
                cout << x << endl; // The array is [x], sum is x
            }
            else if (n == 2)
            {
                cout << x + 2 << endl; // The array is [1, x + 1], sum is x + 2
            }
            else
            {
                cout << x + 4 << endl; // The array is [1, 1, x + 2], sum is x + 4
            }
        }
    }
}

int main()
{
    solve();
    return 0;
}
