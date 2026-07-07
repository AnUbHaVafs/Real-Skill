#include <bits/stdc++.h>
using namespace std;

int calMexTillPrevFunc(map<int,bool>&findMex, int&j){
    while(findMex[j]!=false)j++;
    return j;
    // sort(ans.begin(),ans.end());
    // int j=0;
    // int i=0;
    // for(i=0;i<ans.size();i++){
    //     // cout<<"ans->"<<ans[i];
    //     if(ans[i]>=0){
    //         if(ans[i]!=j)return j;
    //         else j++;
    //         // if(i+1>=ans.size())return ans[i]+1;
    //         // else {
    //         //     if(ans[i+1]-ans[i]>1)return ans[i]+1;
    //         // }
    //     }
    // }
    // if(i==ans.size())return j;
    // // cout<<endl;
    // return -1;
    // for (auto i = m.begin(); i != m.end(); i++){
    //     if(i->second==0)return i->first;
    // }
    // int n=ans.size();
    // // cout<<"ans-->";
    // // for(int i=0;i<n;i++)cout<<ans[i];
    // // cout<<endl;
    // int m =2*pow(10,5);
    // // cout<<m<<endl;
    // vector<int>hashArr(m,-1);
    // // for(int i=0;i<m;i++)cout<<hashArr[i]<<endl;
    // for(int i=0;i<n;i++)hashArr[ans[i]]=1;
    // // cout<<hashArr[1]<<endl;
    // for(int i=0;i<m;i++){
    //     if(hashArr[i]==-1)return i;
    // }
    // // int i=0;
    // // while(true){
    // //     if(i>=hashArr.size())break;
    // //     // cout<<i<<hashArr[i]<<endl;
    // //     // cout<<"________________"<<endl;
    // //     if(hashArr[i++]==-1)return i;
    // // }
    // return -1;
}

int main()
{
    int tt;
    cin >> tt;
    while (tt--)
    {
        int n, k;
        cin >> n;
        vector<int>v(n);
        for(int i=0;i<n;i++)cin>>v[i];
        map<int,bool>findMex;
        for(int i=0;i<=n;i++){
            findMex[i]=false;
        }
        // for(int i=0;i<2*pow(10,5);i++)findMex[i]=0;

        int j=0;
        vector<int>ans;
        for(int i=0;i<n;i++){
            if(i==0){
                // cout<<i<<"-->";
                if(v[i]==1)ans.push_back(0);
                else if(v[i]<0)ans.push_back(abs(v[i]));
                else ans.push_back(-1*v[i]);
                if(ans[i]>=0){
                    findMex[ans[i]] = true;
                }
                
                // if(ans[0]>=0) findMex[ans[0]]=1;
                // cout<<ans[i]<<endl;
            }
            else{
                // cout << i << "-->";
                int calMexTillPrev = calMexTillPrevFunc(findMex,j);
                // cout << "calMexTillPrev-->" << calMexTillPrev << endl;
                if(calMexTillPrev==-1){
                    // cout << "no calMexTillPrevFunc-->"<<endl;
                    break;
                }
                if(v[i]==1)ans.push_back(calMexTillPrev);
                else if(v[i]<0)ans.push_back(calMexTillPrev+abs(v[i]));
                else{
                    ans.push_back(calMexTillPrev);
                    if (ans[i] >= 0)
                    {
                        findMex[ans[i]] = true;
                    }
                    if (v[i] != calMexTillPrevFunc(findMex,j) - ans[ans.size() - 1])
                    {
                        if (ans[i] >= 0)
                        {
                            findMex[ans[i]] = false;
                        }
                        ans.pop_back();
                        // findMex[calMexTillPrev]=0;
                        ans.push_back(calMexTillPrev - v[i]);
                    }
                }
                if(ans[i]>=0)findMex[ans[i]] = true;
                // cout<<ans[i]<<endl;
            }
        }
        if(ans.size()!=n)cout<<"size don't match-->"<<endl;
        map<int,int>freq;
        for(int i=0;i<ans.size();i++){
            freq[ans[i]]++;
            if(freq[ans[i]]>1){
                cout << "-1-->not valid p --> repeating numbers in ans--" << endl;
                break;
            }
        }
        for(int i=0;i<n;i++)cout<<ans[i]<<" ";
        cout<<endl;
    }
    return 0;
}