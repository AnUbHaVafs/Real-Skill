#include<iostream>
#include<bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin>>t;
    while(t--){
        string pressed;
        cin>>pressed;
        int n=pressed.length();
        if(n==0){
            cout<<endl;
            continue;
        }
        stack <int> lastUpperCase;
        stack <int> lastLowerCase;
        for(int i=0;i<n;i++){
            if(pressed[i]=='b'){
                if(lastLowerCase.empty())continue;
                lastLowerCase.pop();
                continue;
            }
            if(pressed[i]=='B'){
                if(lastUpperCase.empty())continue;
                lastUpperCase.pop();
                continue;
            }
            isupper(pressed[i])?lastUpperCase.push(i):lastLowerCase.push(i);            
        }
        vector<int>order;
        while(!lastUpperCase.empty()){
            order.push_back(lastUpperCase.top());
            lastUpperCase.pop();
        }
        while(!lastLowerCase.empty()){
            order.push_back(lastLowerCase.top());
            lastLowerCase.pop();
        }
        
        if(order.empty()){
            cout<<endl;
            continue;
        }
        sort(order.begin(),order.end());
        string typedString="";
        for(int i=0;i<order.size();i++){
            string key(1, pressed[order[i]]);
            typedString += key;
        }
        cout<<typedString<<endl;
    }
    return 0;
}