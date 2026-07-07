#include<iostream>
#include<bits/stdc++.h>
using namespace std;

void build(int v, int tl, int tr, vector<int>&arr, vector<int>&t){
    if(tl==tr){
        t[v]=arr[tl];
    }
    else{
        int tm = (tl + tr) / 2;
        build(2 * v, tl, tm, arr, t);
        build(2 * v + 1, tm + 1, tr, arr, t);
        t[v]= max(t[2*v],t[2*v+1]);
    }
}

int get_max(int v, int tl, int tr, int l, int r, vector<int>&t){
    if(l>r)return 0;
    if(l==tl && r==tr)return t[v];
    int tm=(tl+tr)/2;
    return max(get_max(2*v,tl,tm,l,min(tm,r),t),get_max(2*v+1,tm+1,tr,max(l,tm+1),r,t));
}

void solve(vector<int>&arr, vector<int>&t){
    int n = arr.size();
    build(1,0,n-1,arr,t);
    // max queries
    int l=2,r=5;
    cout<< get_max(1,0,n-1,l,r,t);
}

int main(){
    int n;
    cin>>n;
    vector<int> arr(n);
    for(int i=0;i<n;i++)cin>>arr[i];
    // segment tree t
    vector<int> t(4*n);
    solve(arr,t);
    
    return 0;
}