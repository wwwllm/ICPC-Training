#include <bits/stdc++.h>
#define int long long
using namespace std;

struct DSU
{
    vector<int> f, siz;
    int cnt;

    DSU() {}
    DSU(int n) { init(n); }

    void init(int n)
    {
        f.resize(n);
        iota(f.begin(), f.end(), 0);
        siz.assign(n, 1);
        cnt = n;
    }

    int find(int x)
    {
        return x == f[x] ? f[x] : f[x] = find(f[x]);
    }

    bool merge(int x, int y)
    {
        x = find(x);
        y = find(y);
        if (x == y)
            return 0;
        siz[x] += siz[y];
        cnt--;
        f[y] = x;
        return 1;
    }

    int esize(int x)
    {
        return siz[find(x)];
    }

    int count()
    {
        return cnt;
    }
};
void solve()
{
    int n, m, q;
    cin >> n >> m >> q;
    vector<array<int, 3>> e(m);
    for (auto &[u, v, w] : e)
        cin >> u >> v >> w;
    DSU dsu(n + 1);
    ranges::sort(e, [&](array<int, 3> &a, array<int, 3> &b)
                 { return a[2] < b[2]; });
    int ans = 0;
    vector<int> val = {0};
    for (auto [u, v, w] : e)
    {
        if (dsu.merge(u, v))
        {
            val.push_back(w);
        }
        else
        {
            ans += w;
        }
    }
    int cnt = dsu.cnt - 1;
    ranges::sort(val);
    int N = val.size() - 1;
    for (int i = 1; i <= N; i++)
        val[i] += val[i - 1];

    while (q--)
    {
        int x;
        cin >> x;
        auto f = [&](int y)
        {
            int e = cnt - 1 + N - y;
            int res = ans + val[N] - val[y] - e * (e + 1) / 2 * x;
            return res;
        };
        // cerr << f(N - 1) << '\n';
        int lo = 0, hi = N, res;
        while (hi - lo > 3)
        {
            int m1 = lo + (hi - lo) / 3;
            int m2 = hi - (hi - lo) / 3;
            if (f(m1) < f(m2))
                lo = m1 + 1;
            else
                hi = m2 - 1;
        }
        res = f(lo);
        for (int i = lo + 1; i <= hi; i++)
        {
            res = max(res, f(i));
        }
        cout << res << ' ';
    }
    cout << '\n';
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