#include <bits/stdc++.h>

#define int long long
using namespace std;

const int inf = 1e9;
struct Info
{
    int min;
    Info() : min(inf) {};
    Info(int value) : min(value) {};
    Info operator+(const Info &other) const
    {
        Info res;
        res.min = std::min(min, other.min);
        return res;
    }
};
struct SegTree
{
    int n;
    vector<int> tag;
    vector<Info> info;
    SegTree(int _n) : n(_n), tag(4 * _n, inf), info(4 * n, Info(0)) {};
    void pull(int p) // 更新上移
    {
        info[p] = info[p << 1] + info[p << 1 | 1];
    }
    void chmin(int p, int v)
    {
        tag[p] = min(v, tag[p]);
        info[p].min = min(v, info[p].min);
    }
    void push(int p) // 懒标记下放
    {
        chmin(p << 1, tag[p]);
        chmin(p << 1 | 1, tag[p]);
        tag[p] = inf;
    }
    // 区间查询[x,y)
    Info query(int p, int l, int r, int x, int y)
    {
        if (l >= y || r <= x)
            return {};
        if (l >= x && r <= y)
        {
            return info[p];
        }
        int mid = l + r >> 1;
        push(p);
        return query(p << 1, l, mid, x, y) + query(p << 1 | 1, mid, r, x, y);
    };
    Info query(int x, int y)
    {
        return query(1, 0, n, x, y);
    };
    // 区间修改[x,y)
    void rangeMin(int p, int l, int r, int x, int y, int v)
    {
        if (l >= y || r <= x)
            return;
        if (l >= x && r <= y)
        {
            return chmin(p, v);
        }
        int mid = l + r >> 1;
        push(p);
        rangeMin(p << 1, l, mid, x, y, v);
        rangeMin(p << 1 | 1, mid, r, x, y, v);
        pull(p);
    };
    void rangeMin(int x, int y, int v)
    {
        rangeMin(1, 0, n, x, y, v);
    }
    // 单点修改
    void modify(int p, int l, int r, int x, int v)
    {
        if (r - l == 1)
        {
            info[p].min += v;
            return;
        }
        int mid = l + r >> 1;
        push(p);
        if (x < mid)
        {
            modify(p << 1, l, mid, x, v);
        }
        else
        {
            modify(p << 1 | 1, mid, r, x, v);
        }
        pull(p);
    }
    void modify(int x, int v)
    {
        modify(1, 0, n, x, v);
    }
};
void solve()
{
    int n, m;
    cin >> n >> m;
    vector<array<int, 4>> op(m);
    for (auto &[a, b, c, d] : op)
        cin >> a >> b >> c >> d;
    vector<int> w(n + 1);
    int sum = 0;
    int val = inf;
    SegTree t(n + 1);
    vector<int> vis(n + 1);
    for (int i = 0; i < m; i++)
    {
        auto [a, b, c, d] = op[i];
        sum += c;
        t.rangeMin(1, n + 1, val);
        t.modify(a, c ? -1 : 1);
        t.modify(b, c ? -1 : 1);
        val = t.query(d, d + 1).min;
        vis[d] = 1;
        t.modify(d, inf);
    }
    int ans = inf;
    for (int i = 1; i <= n; i++)
    {
        if (!vis[i])
            ans = min(ans, min(t.query(i, i + 1).min, val) + sum);
    }
    cout << ans << '\n';
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    // cin >> t;
    while (t--)
        solve();
    return 0;
}