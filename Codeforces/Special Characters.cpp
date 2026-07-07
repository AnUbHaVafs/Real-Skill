#include<bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        if(n%2==1){
            cout<<"NO"<<endl;
        }
        else{
            string ans = "";
            int cnt = 0;
            bool flag = false;
            for (int i = 0; i < n; i++)
            {
                if (cnt == 2)
                {
                    cnt = 0;
                    flag = !flag;
                }
                if (!flag)
                {
                    ans += 'A';
                }
                else
                {
                    ans += 'B';
                }
                cnt++;
            }
            cout<<"YES"<<endl;
            cout << ans << endl;
        }
    }
    return 0;
}