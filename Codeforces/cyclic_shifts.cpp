#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> sorted_cyclic_shift(int t, vector<pair<int, int>> &test_cases)
{
    vector<vector<int>> result;
    for (int i = 0; i < t; ++i)
    {
        int n = test_cases[i].first;
        int k = test_cases[i].second;
        if (k == 1)
        {
            // If k is 1, then any strictly increasing sequence will work
            vector<int> arr(n);
            for (int j = 0; j < n; ++j)
            {
                arr[j] = j + 1;
            }
            result.push_back(arr);
        }
        else if (k == 2)
        {
            // If k is 2, then construct an array with 1 followed by (n-1) 2s
            vector<int> arr(n);
            arr[0] = 1;
            for (int j = 1; j < n; ++j)
            {
                arr[j] = 2;
            }
            result.push_back(arr);
        }
        else
        {
            result.push_back({-1});
        }
    }
    return result;
}

int main()
{
    int t;
    cin >> t; // Number of test cases
    vector<pair<int, int>> test_cases(t);
    for (int i = 0; i < t; ++i)
    {
        int n, k;
        cin >> n >> k;
        test_cases[i] = make_pair(n, k);
    }

    // Calling the function
    vector<vector<int>> output = sorted_cyclic_shift(t, test_cases);

    // Output
    for (const auto &arr : output)
    {
        for (int num : arr)
        {
            cout << num << " ";
        }
        cout << endl;
    }

    return 0;
}
