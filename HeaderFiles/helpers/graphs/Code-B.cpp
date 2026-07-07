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
        vector<char> v(n);
        for (int i = 0; i < n; i++)
            cin >> v[i];
        int countUs = 0;
        for(int i=0;i<n;i++){
            if(v[i]=='U')countUs++;
        }    
        if(countUs%2==0)cout<<"no"<<endl;
        else cout<<"yes"<<endl;
    }
    return 0;
}