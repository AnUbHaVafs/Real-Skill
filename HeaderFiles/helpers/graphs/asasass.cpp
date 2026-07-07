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
        vector<int> nums1(n);
        for (int i = 0; i < n; i++) cin >> nums1[i];
        vector<int> nums2(n);
        for (int i = 0; i < n; i++) cin >> nums2[i];

        // soln 
        int i=0,j=0;
        int ans=0;
        while(i!=n && j!=n){
            if (nums1[i] > nums2[j])
            {
                ans++;
                j++;
            }
            else{
                i++;
                j++;
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}