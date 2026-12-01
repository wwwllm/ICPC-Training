#include <bits/stdc++.h>

#define int long long
using namespace std;

const int mod = 998244353;
struct Info
{
    int sum;
    Info() : sum() {};
    Info(int value) : sum(value) {};
    Info operator+(const Info &other) const
    {
        Info res;
        res.sum = (sum + other.sum) % mod;
        return res;
    }
};
struct SegTree
{
    int n;
    vector<Info> info;
    SegTree(int _n) : n(_n), info(4 * _n) {};
    void pull(int p) // 更新上移
    {
        info[p] = info[p << 1] + info[p << 1 | 1];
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
        return query(p << 1, l, mid, x, y) + query(p << 1 | 1, mid, r, x, y);
    };
    Info query(int x, int y)
    {
        return query(1, 0, n, x, y);
    };
    // 单点修改
    void modify(int p, int l, int r, int x, const Info &v)
    {
        if (r - l == 1)
        {
            info[p] = v;
            return;
        }
        int mid = l + r >> 1;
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
        modify(1, 0, n, x, Info(v));
    }
};
void solve()
{
    int p, q;
    cin >> p >> q;
    vector<array<int, 2>> P(p), Q(q);
    vector<int> b;
    for (auto &[x, y] : P)
    {
        cin >> x >> y;
        b.push_back(x);
    }
    for (auto &[x, y] : Q)
    {
        cin >> x >> y;
        b.push_back(x);
    }
    ranges::sort(b);
    b.erase(unique(b.begin(), b.end()), b.end());
    int m = b.size();

    auto find = [&](int x) -> int
    { return ranges::lower_bound(b, x) - b.begin(); };

    auto init = [&](vector<array<int, 2>> &op) -> vector<array<int, 2>>
    {
        int n = op.size();
        vector<array<int, 2>> res(m, {-1, -1});
        for (int i = 0; i < n; i++)
        {
            res[find(op[i][0])] = {i, op[i][1]};
        }
        return res;
    };

    auto ta = init(P);
    auto tb = init(Q);

    int n;
    vector<int> id(m, -1), x;
    {
        vector<int> tmp;
        for (int i = 0; i < m; i++)
        {
            if (ta[i][0] == -1 || tb[i][0] == -1)
                continue;
            if (ta[i][1] != tb[i][1])
                tmp.push_back(i);
        }
        n = tmp.size();
        if (n == 0)
        {
            cout << 1 << '\n';
            return;
        }
        ranges::sort(tmp, [&](int x, int y)
                     { return ta[x][0] < ta[y][0]; });

        for (int i = 0; i < n; i++)
        {
            id[tmp[i]] = i;
        }

        ranges::sort(tmp, [&](int x, int y)
                     { return tb[x][0] < tb[y][0]; });

        for (int i = 0; i < n; i++)
        {
            x.push_back(id[tmp[i]]);
        }
    }

    vector<int> pos(n);
    for (int i = 0; i < n; i++)
    {
        pos[x[i]] = i;
    }
    SegTree t(n);
    for (int i = 0; i < n; i++)
    {
        int val = (t.query(0, pos[i]).sum + 1) % mod;
        t.modify(pos[i], val);
    }
    cout << (t.query(0, n).sum + 1) % mod << '\n';
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    cin >> t;
    while (t--)
        solve();
    return 0;
}