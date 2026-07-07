#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double
#define pb push_back
#define ff first
#define ss second
#define vi vector<int>
#define vll vector<ll>
#define pii pair<int,int>
#define pll pair<ll,ll>
#define all(x) x.begin(),x.end()
#define rall(x) x.rbegin(),x.rend()
#define sz(x) (int)x.size()
#define endl '\n'
#define yes cout<<"YES\n"
#define no cout<<"NO\n"

const ll mod = 998244353;
const int mx = 100;

int mu[mx+1];
ll cf[mx+1][mx+1];
vi dv[mx+1];

ll binpow(ll a,ll b)
{
    ll res=1;

    while(b)
    {
        if(b&1)
        {
            res = (res*a)%mod;
        }
        a=(a*a)%mod;
        b>>= 1;
    }

    return res;
}

int main() {
	// your code goes here

    vi pr;
    vi lp(mx + 1,0);

    mu[1]=1;

    for(int i=2 ; i<=mx ; i++)
    {
        if(!lp[i])
        {
            lp[i] = i;
            pr.pb(i);
            mu[i] = -1;
        }

        for(auto p:pr)
        {
            if(p>lp[i] || 1LL*i*p>mx)
            {
                break;
            }

            lp[i*p]=p;

            if(p==lp[i])
            {
                mu[i*p]=0;
            }
            else
            {
                mu[i*p]=-mu[i];
            }
        }
    }

    for(int d=1; d<=mx; d++)
    {
        for(int j=d; j<=mx; j+=d)
        {
            dv[j].pb(d);
        }
    }

    for(int d1=1; d1<=mx; d1++)
    {
        for(int d2=1; d2<=mx; d2++)
        {
            ll cur=0;

            for(auto a:dv[d1])
            {
                if(a==1) continue;

                for(auto b:dv[d2])
                {
                    if(b==1) continue;

                    if(__gcd(a,b) != 1)
                    {
                        continue;
                    }

                    cur+= 1LL*mu[d1 / a]*mu[d2 / b];
                }
            }

            cf[d1][d2]=cur;
        }
    }

    int t;
    cin >> t;

    while(t--)
    {
        ll n;
        int m;

        cin>>n>> m;

        vi cnt(m + 1);

        for(int i=1; i<=m; i++)
        {
            cnt[i]=m/i;
        }

        ll ans=0;

        for(int d1=1; d1<=m; d1++)
        {
            for(int d2=1; d2<=m; d2++)
            {
                ll c=cf[d1][d2];

                if(!c)
                {
                    continue;
                }

                ll l=1LL*d1/__gcd(d1,d2)*d2;

                if(l>m)
                {
                    continue;
                }

                ll ways=1LL*cnt[d1]*cnt[d2]%mod;
                ways=ways*binpow(cnt[l], n - 2)%mod;

                ans=(ans+c*ways)%mod;
            }
        }

        ans%=mod;

        if(ans<0)
        {
            ans+=mod;
        }

        cout<<ans<<endl;
    }
    return 0;
}