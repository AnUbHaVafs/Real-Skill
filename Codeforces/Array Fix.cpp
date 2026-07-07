#include<bits/stdc++.h>
using namespace std;

bool isSorted(vector<int>&v){
    int n=v.size();
    if(n==1)return true;
    for(int i=1;i<n;i++){
        if(v[i]<v[i-1])return false;
    }
    return true;
}

bool canBecomeSorted(int i, vector<int>&v, vector<int> storage){
    if(i==v.size())return true;
    int n=v.size();

    // not_broke
    storage.push_back(v[i]);
    bool not_broke = false;
    if (isSorted(storage))
    {
        not_broke = canBecomeSorted(i + 1, v, storage);
    }
    storage.pop_back();

    // broke
    int curr = v[i];
    vector<int> temp;
    bool broke=false;
    if(curr>=10){
        while (curr > 0)
        {
            int last = curr % 10;
            temp.push_back(last);
            curr /= 10;
        }
        reverse(temp.begin(), temp.end());
        for(int j=0;j<temp.size();j++){
            storage.push_back(temp[j]);
        }
        if(isSorted(storage)){
            broke=canBecomeSorted(i+1,v,storage);
        }
    }
    return broke || not_broke ;
}

int main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector<int>v(n,0);
        for(int i=0;i<n;i++)cin>>v[i];
        vector<int> storage;
        bool ans = canBecomeSorted(0, v, storage);
        if(ans)cout<<"YES"<<endl;
        else cout<<"NO"<<endl;
    }
    return 0;
}