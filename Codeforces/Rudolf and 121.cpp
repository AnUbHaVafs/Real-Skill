#include <bits/stdc++.h>
using namespace std;

int solve(int n, vector<int> &v){
    for(int i=1;i<n-1;i++){
        int numOfOpers = v[i-1];
        v[i - 1] -= numOfOpers*1;
        v[i] -= numOfOpers*2;
        v[i + 1] -= numOfOpers*1;
        if(v[i]<0 || v[i+1]<0)return false;
    }
    for(int i=0;i<n;i++){
        if(v[i]!=0)return false;
    }
    return true;
}

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int n, m, k;
        cin >> n;
        vector<int> v(n);
        for (int i = 0; i < n; i++)
            cin >> v[i];

        if (solve(n, v))cout<<"yes"<<endl;
        else cout<<"no"<<endl;
    }
    return 0;
}