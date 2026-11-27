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
    int n, d;
    cin >> n >> d;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    {
        bool ok = 1;
        for (int i = 0; i < n; i++)
        {
            int l = ranges::lower_bound(a, a[i] + d) - a.begin(), r = ranges::lower_bound(a, a[i] + 2 * d) - a.begin();
            if (r - l >= 1)
                ok = 0;
        }
        if (ok)
        {
            cout << 1 << '\n';
            return;
        }
    }
    {
        bool ok = 1;
        for (int i = 0; i < n; i++)
        {
            int l = ranges::lower_bound(a, a[i] + 2 * d) - a.begin(), r = ranges::lower_bound(a, a[i] + 3 * d) - a.begin();
            if (r - l >= 1)
                ok = 0;
        }
        if (ok)
        {
            cout << 2 << '\n';
            return;
        }
    }
    {
        DSU dsu(2 * n);
        DSU nxt(n);
        bool ok = 1;
        for (int i = 0; i < n; i++)
        {
            int l = ranges::lower_bound(a, a[i] + d) - a.begin(), r = ranges::lower_bound(a, a[i] + 2 * d) - a.begin();
            if (r - l >= 1)
            {
                for (int j = nxt.find(l); j + 1 < r; j = nxt.find(j + 1))
                {
                    dsu.merge(j, j + 1);
                    dsu.merge(j + n, j + 1 + n);
                    nxt.f[j] = nxt.find(j + 1);
                }
                dsu.merge(i, l + n);
                dsu.merge(i + n, l);
            }
                }
        for (int i = 0; i < n; i++)
        {
            ok &= !(dsu.find(i) == dsu.find(i + n));
        }
        if (ok)
        {
            cout << 2 << '\n';
            return;
        }
    }
    cout << 3 << '\n';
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