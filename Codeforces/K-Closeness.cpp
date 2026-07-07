#include <bits/stdc++.h>
using namespace std;
// #define int long long

int main()
{
    int tt;
    cin >> tt;
    while (tt--)
    {
        int n, k;
        cin >> n >> k;
        vector<int> v(n);
        for (int i = 0; i < n; i++) cin >> v[i];
        // sort(v.begin(), v.end());
        int mx=INT_MIN;
        for(int i=0;i<n;i++)mx=max(mx,v[i]);
        int ans = 0;
        // cout<<mx<<endl;
        
        for (int i = 0; i < n; i++){
            int minVal = INT_MAX;
            while(v[i]+k<=mx)v[i]+=k;
            v[i] = (abs(v[i]-mx) < abs(v[i]-mx+k))?v[i]:v[i]+k;

            // int multiplesToReachLimit = floor((abs(mx - v[i])) / k);
            // int newValue = v[i] + k*multiplesToReachLimit;
            // int lowerVal = newValue;
            // int upperVal = newValue + k;
            // int closestVal = (abs(mx-lowerVal)<abs(mx-upperVal)?lowerVal:upperVal);
            // v[i]=closestVal;
            
        }
        int mxEle = 0;
        int minEle = mx;
        for (int i = 0; i < n; i++)
        {
            mxEle=max(mxEle,v[i]);
            // cout<<v[i]<<" ";
            minEle=min(minEle,v[i]);
        }
        // cout<<endl;
        cout << abs(mxEle - minEle) << endl;
    }
    return 0;
}