#include <bits/stdc++.h>
#define int long long

using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n), b(n), c;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        c.push_back(a[i]);
    }
    for (int i = 0; i < n; i++)
    {
        cin >> b[i];
        c.push_back(b[i]);
    }
    ranges::sort(c);
    c.erase(unique(c.begin(), c.end()), c.end());
    auto find = [&](int x) -> int
    {
        return ranges::lower_bound(c, x) - c.begin();
    };
    int m = c.size();
    vector<int> cnta(m), cntb(m);
    for (int i = 0; i < n; i++)
    {
        cnta[find(a[i])]++;
        cntb[find(b[i])]++;
    }

    vector<array<int, 2>> pos(m);
    for (int i = 0; i < m; i++)
    {
        pos[i] = {c[i] - cntb[i], i};
    }
    ranges::sort(pos);
    int cur = 0;
    bool ok = 1;

    for (int i = 0; i < m && ok; i++)
    {
        auto [d, idx] = pos[i];
        if (cur >= d)
        {
            cur += cntb[idx];
        }
        else if (cnta[idx] < cntb[idx])
        {
            ok = 0;
        }
    }
    cout << (ok ? "YES\n" : "NO\n");
}

signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);

    int T = 1;
    cin >> T;
    while (T--)
    {
        solve();
    }
    return 0;
}