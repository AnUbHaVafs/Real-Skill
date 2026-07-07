#include <bits/stdc++.h>
using namespace std;

int isMatch(string &s, int i, string &t, int n)
{
    int m = t.size();
    int j=0;
    while(j!=m){
        if (i + j >= n || s[i + j] != t[j])
            return false;
        j++;    
    }
    return true;
}

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        string s;
        cin>>s;
        string s1 = "pie";
        string s2 = "map";
        int cnt=0;
        
        for(int i=0;i<n;i++){
            if(s[i]=='p'){
                if(isMatch(s,i,s1,n)){
                    i += 2;
                    cnt++;
                }
            }
            else if(s[i]=='m'){
                if (isMatch(s, i, s2, n))
                {
                    i += 2;
                    cnt++;
                }
            }
        }
        cout<<cnt<<endl;


    }
    return 0;
}