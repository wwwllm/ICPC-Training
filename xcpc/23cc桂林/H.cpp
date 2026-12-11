#include <bits/stdc++.h>
#define int long long
using namespace std;

const int inf = 1e9;
void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> val(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> val[i];
    vector adj(n + 1, vector<int>());
    for (int i = 0; i < n - 1; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<array<int, 2>> dp(n + 1, {-inf, -inf});
    int root = 1;
    int ans = 0;
    auto dfs = [&](auto &&self, int u, int f) -> void
    {
        dp[u][val[u] & 1] = val[u];
        for (auto v : adj[u])
        {
            if (f == v)
                continue;
            self(self, v, u);
            array<int, 2> ndp = dp[u];
            for (auto i : {0, 1})
            {
                if (dp[v][i] == -inf)
                    continue;
                for (auto j : {0, 1})
                {
                    if (dp[u][j] == -inf)
                        continue;
                    ndp[i ^ j] = max(ndp[i ^ j], dp[u][j] + dp[v][i]);
                }
            }
            dp[u] = ndp;
        }
        if (dp[u][k & 1] >= k)
        {
            dp[u] = {-inf, -inf};
            ans++;
        }
    };
    dfs(dfs, root, 0);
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