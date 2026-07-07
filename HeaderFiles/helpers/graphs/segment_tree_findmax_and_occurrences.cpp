#include <iostream>
#include <bits/stdc++.h>
using namespace std;

pair<int,int> combine(pair<int,int>a, pair<int,int>b){
    if(a.first>b.first)return a;
    if(b.first > a.first)return b;
    return make_pair(a.first, a.second+b.second);
}

void build(int v, int tl, int tr, vector<int> &arr, vector<pair<int,int>>&t)
{
    if (tl == tr)
    {
        t[v] = make_pair(arr[tl],1);
    }
    else
    {
        int tm = (tl + tr) / 2;
        build(2 * v, tl, tm, arr, t);
        build(2 * v + 1, tm + 1, tr, arr, t);
        t[v] = combine(t[2 * v], t[2 * v + 1]);
    }
}

pair<int,int> get_max(int v, int tl, int tr, int l, int r, vector<pair<int,int>>&t)
{
    if (l > r)
        return make_pair(-1e9,1);
    if (l == tl && r == tr)
        return t[v];
    int tm = (tl + tr) / 2;
    return combine(get_max(2 * v, tl, tm, l, min(tm, r), t), get_max(2 * v + 1, tm + 1, tr, max(l, tm + 1), r, t));
}

void solve(vector<int> &arr, vector<pair<int,int>>&t)
{
    int n = arr.size();
    build(1, 0, n - 1, arr, t);
    // max queries
    int l = 2, r = 4;
    pair<int,int> ans = get_max(1, 0, n - 1, l, r, t);
    cout<<ans.first<<" "<<ans.second<<endl;
}

int main()
{
    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++)
        cin >> arr[i];
    // segment tree t
    vector<pair<int,int>> t(4 * n);
    solve(arr, t);

    return 0;
}