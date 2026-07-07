#include <bits/stdc++.h>
using namespace std;

int main()
{
    int tt;
    cin >> tt;
    while (tt--)
    {
        int n,k;
        cin >> n>> k;
        vector<long long> cards(n);
        for (int i = 0; i < n; i++) cin >> cards[i];
        
        //soln
        map<long long, long long> cardsTypeFreq;
        long long sum = 0;
        for(int i=0;i<n;i++){
            cardsTypeFreq[i + 1]=0;
        }
        for(int i=0;i<n;i++){
            sum+=cards[i];
            cardsTypeFreq[i+1]=cards[i];
        }
        vector<long long> final;
        int true_size = sum+k;
        // cout<<true_size<<endl;
        
        while(final.size()!=true_size){
            for(int i=0;i<n;i++){
                if (cardsTypeFreq [i+1]> 0)
                {
                    cardsTypeFreq[i+1]--;
                    final.push_back(i+1);
                }
                else{
                    if(k>0){
                        final.push_back(i+1);
                        k--;
                    }
                }
            }
        }
        // cout << final.size() << endl;
        // for(int i=0;i<final.size();i++){
        //     cout<<final[i]<<" ";
        // }
        // cout<<endl;
        // sliding window solution
        int i=0,j=n-1;
        set<long long> s;
        int ans=0;
        while(j<final.size()){
            // cout<<"----"<<endl;
            // cout<<final[j]<<" ";
            // cout<<endl;
            if(j+1<final.size()){
                if(final[j+1]==final[i]){
                    ans++;
                    j++;
                    i++;
                }
                else{
                    // cout<<"finally="<<j<<endl;
                    // ans++;
                    while(j<final.size()){
                        if(final[j]>n/2)s.insert(final[j]);
                        j++;
                    }
                    ans+=s.size();
                    break;
                }
            }
            else{
                ans++;
                break;
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}