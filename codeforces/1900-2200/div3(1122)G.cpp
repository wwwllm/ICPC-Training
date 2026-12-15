#include <bits/stdc++.h>

#define int long long
using namespace std;

// https://codeforces.com/problemset/problem/2266/G

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i++)
        cin >> b[i];
    vector adj(n + 1, vector<int>());
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> d(n + 1);
    int root = 1;
    auto calc = [&](int u) -> int
    {
        if (d[u] == 0)
            return a[u];
        int r = b[u] - a[u] - 1;
        int c = r / d[u];
        while ((c + 1) * d[u] + a[u] <= b[u] - 1)
            c++;
        return a[u] + c * d[u];
    };
    auto dfs = [&](auto &&self, int u, int f) -> void
    {
        int G = 0;
        for (auto v : adj[u])
        {
            if (v == f)
                continue;
            self(self, v, u);
            G += a[v];
        }
        for (auto v : adj[u])
        {
            if (v == f)
                continue;
            G = gcd(G, d[v]);
        }
        if (gcd(G, b[u]) != b[u])
            d[u] = gcd(G, b[u]);
        else
            d[u] = 0;
    };
    dfs(dfs, root, 0);
    int ans = 0;
    for (int i = 1; i <= n; i++)
    {
        ans += calc(i);
    }
    cout << ans << '\n';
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