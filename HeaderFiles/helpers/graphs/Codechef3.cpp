#include <bits/stdc++.h>
using namespace std;

int main()
{
    // your code goes here
    int tt;
    cin >> tt;
    while (tt--)
    {
        int n;
        cin >> n;
        vector<int> X(n);
        vector<int> P(n);
        for (int i = 0; i < n; i++){
            cin>>X[i];
        }
        for (int i = 0; i < n; i++){
            cin>>P[i];
        }
        
        vector<int>freqLeft(n,1);
        vector<int>freqRight(n,1);
        // for left activations
        for(int i=1;i<n;i++){
            if(X[i]-P[i]<=X[i-1])freqLeft[i]+=freqLeft[i-1];
        }
        for(int i=n-2;i>=0;i--){
            if(X[i]+P[i]>=X[i+1])freqRight[i]+=freqRight[i+1];
        }
        // for(int i=0;i<n;i++)cout<<freqLeft[i]<<" ";
        // cout<<endl;
        // for(int i=0;i<n;i++)cout<<freqRight[i]<<" ";
        // cout<<endl;
        bool found = false;
        for(int i=0;i<n;i++){
            if(found)continue;
            int leftCount=0;
            // if moved left
            // next Right or last Left
            leftCount+=freqLeft[i];
            if(i+1<n){
                if(leftCount+freqRight[i+1]>=n){
                    found=true;
                    break;
                }
            }
            if(i!=n-1){
                if(leftCount+freqLeft[n-1]>=n){
                    found=true;
                    break;
                }
            }

            int rightCount=0;
            // if moved right
            // next ball right or last ball left
            rightCount+=freqRight[i];
            int indexOfNextBallToActivate = i+freqRight[i];
            if(indexOfNextBallToActivate<n){
                if(rightCount+freqRight[indexOfNextBallToActivate]>=n){
                    found=true;
                    break;
                }
            }
            if(i!=n-1){
                if(rightCount+freqLeft[n-1]>=n){
                    found=true;
                    break;
                }
            }
        }
        if(found)cout<<"yes"<<endl;
        else cout<<"no"<<endl;

        
    }
    return 0;
}
