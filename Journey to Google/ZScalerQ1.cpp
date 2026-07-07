#include <bits/stdc++.h>
using namespace std;

int countStableSegments(vector<int> &capacity)
{
    int n = capacity.size();

    if (n < 3)
        return 0;

    int count = 0;
    for (int i = 0; i < n; i++)
    {
        double sum = 0;
        for (int j = i + 1; j < n; j++)
        {
            if (capacity[i] == capacity[j] && (j - i + 1 >= 3) && sum == capacity[j])
            {
                count++;
            }

            sum += capacity[j];
        }
        sum = 0;
    }
    return (int)count;
}

int main()
{
    vector<int> v;
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int a;
        cin >> a;
        v.push_back(a);
    }
    cout << countStableSegments(v) << endl;
    return 0;
}