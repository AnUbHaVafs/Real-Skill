void solve()
{
    cin >> n >> k;
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    vector<int> dp(k + 1, 0); // dp[i] = 1 if winning position, 0 otherwise

    for (int stones = 1; stones <= k; stones++)
    {
        for (int i = 0; i < n; i++)
        {
            if (arr[i] <= stones && dp[stones - arr[i]] == 0)
            {
                dp[stones] = 1;
                break;
            }
        }
    }

    if (dp[k])
    {
        cout << "First" << endl;
    }
    else
    {
        cout << "Second" << endl;
    }
}
