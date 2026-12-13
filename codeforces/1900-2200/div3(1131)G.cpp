#include <bits/stdc++.h>
#include <cassert>
#define int long long
using namespace std;

const int mod = 998244353;
int exp(int a, int b)
{
    int res = 1;
    while (b)
    {
        if (b & 1)
            (res *= a) %= mod;
        (a *= a) %= mod;
        b >>= 1;
    }
    return res;
}
void solve()
{
    int n;
    cin >> n;
    vector<int> x(n + 1), y(n + 1);
    vector adj(n + 1, vector<int>());
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    {
        string s;
        cin >> s;
        for (int i = 1; i <= n; i++)
            x[i] = s[i - 1] - '0';
        cin >> s;
        for (int i = 1; i <= n; i++)
            y[i] = s[i - 1] - '0';
    }
    vector<int> siz(n + 1), fa(n + 1), T(n + 1);
    int root = 1;
    {
        auto dfs = [&](auto &&self, int u, int f) -> void
        {
            fa[u] = f;
            siz[u] = 1;
            T[u] = 1;
            for (auto v : adj[u])
            {
                if (v == f)
                    continue;
                self(self, v, u);
                siz[u] += siz[v];
                T[u] = max(T[u], T[v] + 1);
            }
        };
        dfs(dfs, root, 0);
    }
    for (int i = 1; i <= n; i++)
    {
        ranges::sort(adj[i], [&](int u, int v)
                     { return T[u] > T[v]; });
    }
    vector<vector<int>> cnt(n + 1);
    bool ok = 1;
    if (n == 1)
    {
        cout << (x[1] != y[1]) << '\n';
        return;
    }
    auto dfs = [&](auto &&self, int u) -> void
    {
        if (!ok)
            return;
        if (adj[u].size() == 1 && u != root)
        {
            cnt[u].push_back(x[u] != y[u]);
            return;
        }
        int mx = adj[u][0] == fa[u] ? adj[u][1] : adj[u][0];
        for (auto v : adj[u])
        {
            if (v == fa[u])
                continue;
            self(self, v);
            if (v != mx)
            {
                int l = cnt[u].size();
                int m = cnt[v].size();
                for (int i = 0; i < m && ok; i++)
                    ok &= (cnt[u][l - m + i] == cnt[v][i]);
                cnt[v].clear();
                if (!ok)
                    return;
            }
            else
                cnt[u] = move(cnt[v]);
        }
        if (x[u] != y[u])
        {
            if (x[u] == 0)
                cnt[u].push_back(1);
            else
            {
                cnt[u].push_back(0);
                for (int i = cnt[u].size() - 1; i >= 0; i--)
                {
                    if (cnt[u][i] == 0)
                        cnt[u][i] = 1;
                    else
                    {
                        cnt[u][i] = 0;
                        break;
                    }
                }
            }
        }
        else
            cnt[u].push_back(0);
    };
    dfs(dfs, root);
    if (!ok)
    {
        cout << -1 << '\n';
    }
    else
    {
        int ans = 0;
        for (int i = 0; i < cnt[root].size(); i++)
        {
            ans = (ans * 2 % mod + cnt[root][i]) % mod;
        }
        cout << ans << '\n';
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