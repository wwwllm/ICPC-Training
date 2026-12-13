#include <bits/stdc++.h>
#define int long long
using namespace std;

// https://codeforces.com/problemset/problem/2284/D
void solve(int pid)
{
    if (pid == 0)
    {
        int n;
        cin >> n;
        string s;
        cin >> s;
        vector<array<int, 2>> e;
        if (ranges::count(s, '1') == n - 1)
        {
            for (int i = 1; i < n; i++)
                e.push_back({i, i + 1});
            e.push_back({1, 3});
        }
        else
        {
            s += '1';
            for (int i = 0; i < n; i++)
            {
                for (int j = i + 1; j < n; j++)
                {
                    if (s[i] != s[j])
                        e.push_back({i + 1, j + 1});
                }
            }
        }
        cout << e.size() << '\n';
        for (auto [u, v] : e)
            cout << u << ' ' << v << '\n';
    }
    else
    {
        int n, m;
        cin >> n >> m;
        vector adj(n + 1, vector<int>());
        vector<array<int, 2>> e;
        for (int i = 0; i < m; i++)
        {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
            e.push_back({u, v});
        }
        vector<int> val(n + 1, -1);
        val[0] = 0;
        bool ok = 1;
        auto dfs = [&](auto &&self, int u, int f) -> void
        {
            val[u] = val[f] ^ 1;
            for (auto v : adj[u])
            {
                if (val[v] != -1)
                    ok &= (val[u] ^ val[v]);
                else
                {
                    self(self, v, u);
                }
            }
        };
        dfs(dfs, n, 0);

        if (!ok)
        {
            for (int i = 1; i < n; i++)
                cout << 1;
            cout << '\n';
            return;
        }
        for (int i = 1; i <= n - 1; i++)
            cout << val[i];
        cout << '\n';
    }
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    string s;
    cin >> s >> t;
    while (t--)
        solve((s == "first" ? 0 : 1));
    return 0;
}