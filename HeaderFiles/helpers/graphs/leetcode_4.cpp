#include<bits/stdc++.h>
using namespace std;

int combine(int l1, int r1, int l2, int r2, vector<int> &arr){
    int peaks=0;
    if((r1-l1+1)>=2){
        if(arr[r1]-arr[r1-1]>0 && arr[r1]-arr[l2]>0)peaks++;
    }
    if((r2-l2+1)>=2){
        if(arr[l2]-arr[r1]>0 && arr[l2]-arr[l2+1]>0)peaks++;
    }
    return peaks;
}

void build(int v, int tl, int tr, vector<int> &arr, vector<int> &t)
{
    if(tl==tr){
        t[v]=0;
    }   
    else{
        int tm = (tl + tr) / 2;
        build(2 * v, tl, tm, arr, t);
        build(2 * v + 1, tm + 1, tr, arr, t);
        t[v] = t[2 * v] + t[2 * v + 1] + combine(tl,tm,tm+1,tr,arr);
    }
}

int sum(int v, int tl, int tr, int l, int r, vector<int>&t){
    if(l>r)return 0;
    if(l==tl && r==tr)return t[v];
    int tm = (tl+tr)/2;
    return sum(2*v,tl,tm,l,min(tm,r),t) + sum(2*v+1,tm+1,tr,max(tm+1,l),r,t);
}

void update(int v, int tl, int tr, int pos, int new_val, vector<int>&t){
    if(tl==tr){
        t[v]=new_val;
    }
    else{
        int tm=(tl+tr)/2;
        if(pos<=tm)update(2*v,tl,tm,pos,new_val,t);
        else update(2*v+1,tm+1,tr,pos,new_val,t);
        t[v]=t[2*v]+t[2*v+1];
    }
}

void solve(vector<int> &arr, int n, vector<int> &t)
{
    build(1,0,n-1,arr,t);
    // sum queries
    // int l=2,r=4;
    // cout<<sum(1,0,n-1,l,r,t);
    // update(1,0,n-1,2,3,t);
    // cout<<sum(1,0,n-1,l,r,t);
}

int main(){
    vector<int> arr = {1, 3, -2, 8, -7};
    int n = 5;
    vector<int>t(4*n);
    solve(arr,n,t);
    return 0;
}