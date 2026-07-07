#include <bits/stdc++.h>
using namespace std;

int isMatch(string &s, int i, string &t, int n)
{
    int m = t.size();
    int j = 0;
    while (j != m)
    {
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
        int n,m,s;
        cin >> n >> m >> s;
        vector<pair<int,char>>throws(m);
        for(int i=0;i<m;i++){
            int dist;
            cin>>dist;
            char dirn;
            cin>>dirn;
            throws[i]=make_pair(dist,dirn);
        }
        // for (int i = 0; i < m; i++)
        // {
        //     cout<< throws[i].first<<" ";
        //     cout<< throws[i].second;
        //     cout<<endl;
        // }


        // soln
        vector<int>ans;
        int t=0;
        set<int>unique;
        queue<int>q;
        q.push(s);
        q.push(-1);
        bool done=false;
        while(!q.empty()){
            if(t==m){
                while(q.front()!=-1){
                    int currPly = q.front();
                    unique.insert(currPly);
                    q.pop();
                }
                done=true;
                break;
            }
            if(done)break;
            int currPlayer = q.front();
            q.pop();
            if(currPlayer==-1){
                t++;
                q.push(-1);
            }
            else{
                int distance = throws[t].first;
                char direction = throws[t].second;
                distance = distance % n;

                int clockwiseAdjPlayer = (currPlayer + distance);
                int antiClockWiseAdjPlayer = ((n + currPlayer) - distance);
                if (clockwiseAdjPlayer>n)clockwiseAdjPlayer%=n;
                if (antiClockWiseAdjPlayer>n)antiClockWiseAdjPlayer%=n;
                // cout << "clockwiseAdjPlayer-->" << clockwiseAdjPlayer << endl;
                // cout << "antiClockWiseAdjPlayer-->" << antiClockWiseAdjPlayer << endl;

                if (direction == '?')
                {                    
                    q.push(clockwiseAdjPlayer);
                    q.push(antiClockWiseAdjPlayer);
                }
                else if(direction=='0'){
                    q.push(clockwiseAdjPlayer);
                }
                else{
                    q.push(antiClockWiseAdjPlayer);
                }
            }

        }
        set<int>::iterator itr;
        for (itr = unique.begin();
             itr != unique.end(); itr++)
        {
            ans.push_back(*itr);
            // cout<<"set->"<<*itr<<endl;
        }
        sort(ans.begin(),ans.end());
        int res= ans.size();
        cout<<res<<endl;
        for(int i=0;i<ans.size();i++){
            cout<<ans[i]<<" ";
        }
        cout<<endl;
    }
    return 0;
}