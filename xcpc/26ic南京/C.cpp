#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n, m, k;
    cin >> n >> m >> k;
    set<array<int, 2>> s = {{1, 1}, {1, m}, {n, 1}, {n, m}};
    map<array<int, 2>, int> mp;
    bool ok = 1;
    for (int i = 1; i <= k; i++)
    {
        int x, y, h;
        cin >> x >> y >> h;
        if (s.count({x, y}) == 0)
            ok = 0;
        mp[{x, y}]++;
    }
    if (ok == 0)
    {
        cout << -1 << '\n';
        return;
    }
    if (n * m == 1)
        cout << 0 << '\n';
    else
    {
        if (n == 1)
        {
            cout << abs(mp[{1, 1}] - mp[{1, m}]) << '\n';
        }
        else if (m == 1)
        {
            cout << abs(mp[{1, 1}] - mp[{n, 1}]) << '\n';
        }
        else
        {
            cout << abs(mp[{n, m}] - mp[{1, 1}]) + abs(mp[{1, m}] - mp[{n, 1}]) << '\n';
        }
    }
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