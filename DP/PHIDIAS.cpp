#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second

int W,H,N;
pair<int, int> blocks[201];
int dp[605][605];

int rec(int w, int h){ // min area left after placing n types of marbles in {w,h}
    // cout<<w<<" "<<h<<endl;
    if(w==0 || h==0){
        return 0;
    }

    if(dp[w][h]!=-1){
        return dp[w][h];
    }

    int ans = w*h;
    for(int i=0; i<N; i++){
        int bw = blocks[i].f;
        int bh = blocks[i].s;
        if(bw<=w && bh<=h){
            ans = min(ans, rec(w-bw, bh) + rec(w, h-bh));
            ans = min(ans, rec(bw, h-bh) + rec(w-bw, h));
        }
    }

    return dp[w][h] =  ans;
}

void solve(){
    cin>>W>>H;
    cin>>N;
    for(int i=0; i<N; i++){
        cin>>blocks[i].f>>blocks[i].s;
    }
    memset(dp,-1,sizeof(dp));
    cout<<rec(W,H)<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}