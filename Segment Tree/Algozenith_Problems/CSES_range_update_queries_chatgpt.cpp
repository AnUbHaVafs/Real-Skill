#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);

struct node
{
    ll sum;
    ll lazy_add;
    ll lazy_set;
    bool has_lazy_set;

    node()
    {
        sum = 0;
        lazy_add = 0;
        lazy_set = 0;
        has_lazy_set = false;
    }
};

node merge(node a, node b)
{
    node ans;
    ans.sum = a.sum + b.sum;
    return ans;
}

const int MAXN = 200100;
int arr[MAXN];
node t[4 * MAXN];

void apply_set(int id, int l, int r, ll v)
{
    t[id].sum = (r - l + 1) * v;
    t[id].lazy_set = v;
    t[id].lazy_add = 0;
    t[id].has_lazy_set = true;
}

void apply_add(int id, int l, int r, ll v)
{
    t[id].sum += (r - l + 1) * v;
    if (t[id].has_lazy_set)
        t[id].lazy_set += v;
    else
        t[id].lazy_add += v;
}

void push(int id, int l, int r)
{
    if (l == r)
        return;

    int lc = id << 1;
    int rc = id << 1 | 1;
    int mid = (l + r) >> 1;

    if (t[id].has_lazy_set)
    {
        apply_set(lc, l, mid, t[id].lazy_set);
        apply_set(rc, mid + 1, r, t[id].lazy_set);
        t[id].has_lazy_set = false;
    }

    if (t[id].lazy_add)
    {
        apply_add(lc, l, mid, t[id].lazy_add);
        apply_add(rc, mid + 1, r, t[id].lazy_add);
        t[id].lazy_add = 0;
    }
}

void build(int id, int l, int r)
{
    if (l == r)
    {
        t[id].sum = arr[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(id << 1, l, mid);
    build(id << 1 | 1, mid + 1, r);
    t[id] = merge(t[id << 1], t[id << 1 | 1]);
}

void update(int id, int l, int r, int ql, int qr, ll val, int type)
{
    if (qr < l || r < ql)
        return;

    if (ql <= l && r <= qr)
    {
        if (type == 0)
            apply_set(id, l, r, val);
        else
            apply_add(id, l, r, val);
        return;
    }

    push(id, l, r);
    int mid = (l + r) >> 1;
    update(id << 1, l, mid, ql, qr, val, type);
    update(id << 1 | 1, mid + 1, r, ql, qr, val, type);
    t[id] = merge(t[id << 1], t[id << 1 | 1]);
}

node query(int id, int l, int r, int ql, int qr)
{
    if (qr < l || r < ql)
        return node();
    if (ql <= l && r <= qr)
        return t[id];

    push(id, l, r);
    int mid = (l + r) >> 1;
    return merge(
        query(id << 1, l, mid, ql, qr),
        query(id << 1 | 1, mid + 1, r, ql, qr));
}

void solve()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
        cin >> arr[i];
    build(1, 1, n);

    while (q--)
    {
        int ch, a, b;
        ll x;
        cin >> ch;
        if (ch == 1)
        {
            cin >> a >> b >> x;
            update(1, 1, n, a, b, x, 1); // add
        }
        else if (ch == 2)
        {
            cin >> a >> b >> x;
            update(1, 1, n, a, b, x, 0); // set
        }
        else
        {
            cin >> a >> b;
            cout << query(1, 1, n, a, b).sum << '\n';
        }
    }
}

int main()
{
    IOS
    solve();
    return 0;
}
