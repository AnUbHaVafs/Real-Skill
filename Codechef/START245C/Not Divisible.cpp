#include <bits/stdc++.h>
using namespace std;

int main() {
	int t;
	cin>>t;
	while(t--){
	    int n;
	    cin>>n;
	    vector<int> v(n);
	    vector<int> bad;
	    for(int i=0;i<n;i++){
	        cin>>v[i];
	        if((v[i]+i+1)%(n+1) == 0){
	            bad.push_back(i);
	        }
	    }
	    if(bad.size()%2==1){
	        int x = bad.size()-1;
	        vector<int> ans(n);
	        for(int i=0;i<n;i++){
	            ans[i] = i+1;
	        }
	        for(int i=0;i<bad.size()-1;i+=2){
	            swap(ans[bad[i]],ans[bad[i+1]]);
	        }
	        bool canbe = false;
	        for(int i=0;i<n;i++){
	            int a = ans[bad[x]];
	            int b = ans[i];
	            if(b!=a){
	                if((v[i]+a)%(n+1)!=0){
	                    ans[bad[x]] = b;
	                    ans[i] = a;
	                    canbe = true;
	                    break;
	                }
	            }
	        }
	        if(canbe){
	            for(int x:ans)cout<<x<<" ";
	            cout<<endl;
	        }else{
	            cout<<-1<<endl;
	        }
	    }else{
	        vector<int> ans(n);
	        for(int i=0;i<n;i++){
	            ans[i] = i+1;
	        }
	        for(int i=0;i<bad.size();i+=2){
	            swap(ans[bad[i]],ans[bad[i+1]]);
	        }
	        for(int x:ans)cout<<x<<" ";
	        cout<<endl;
	    }
	}

}