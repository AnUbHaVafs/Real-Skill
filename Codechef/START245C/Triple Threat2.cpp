#include <bits/stdc++.h>
using namespace std;

void solve(){
  int n,x;
  cin>>n>>x;
  int nn = 3*n;
  string ans(nn, '0');
  for(int i=nn-1; i>(nn-1-min(x,n));i--){
    ans[i] = '1';
  }
  if(x>n){
    x-=n;
    int i=nn-1-n, j = nn-1-2*n;
    while(x){
      if(x==1){
        ans[i--]='1';
        x--;
      }
      else{
        ans[i--] = ans[j--] = '1';
        x -= 2;
      }
    }
  }
  cout<<ans<<endl;
}

int main() {
	int tt;
	cin>>tt;
	while(tt--){
	  solve();	
	  
	}
}
