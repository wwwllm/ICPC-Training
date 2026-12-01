#include <bits/stdc++.h>

#define int long long
using namespace std;

const int inf = 1e18;
void solve()
{
    int n;
    cin >> n;
    vector adj(n + 1, vector<int>());
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<array<int, 2>> dp(n + 1, {inf, inf});
    vector<int> vis(n + 1);

    auto dfs = [&](auto &&self, int u, int f) -> void
    {
        if (adj[u].size() == 1 && u != 1)
        {
            dp[u] = {0, 1};
            return;
        }
        for (auto v : adj[u])
        {
            if (v == f)
                continue;
            self(self, v, u);
        }
        vector<int> d;
        int sum = 0;
        for (auto v : adj[u])
        {
            if (v == f)
                continue;
            d.push_back(dp[v][1] - dp[v][0]);
            sum += dp[v][0];
        }
        dp[u] = {sum + 1, sum + 1};
        ranges::sort(d);
        int siz = adj[u].size();
        int tmp = sum;
        for (int i = 0; i < (siz + 1) / 2 - 1; i++)
        {
            tmp += d[i];
        }
        dp[u][0] = min(dp[u][0], tmp);
        tmp = sum;
        for (int i = 0; i < (siz + 1) / 2; i++)
        {
            if (i >= d.size())
            {
                tmp = inf;
                break;
            }
            tmp += d[i];
        }
        dp[u][1] = min(dp[u][1], tmp);
        if (u == 1)
            vis[u] = dp[u][1] > sum;
        else
            vis[u] = dp[u][0] > sum;
    };
    dfs(dfs, 1, 0);
    cout << dp[1][1] << '\n';
    for (int i = 1; i <= n; i++)
    {
        if (vis[i])
        {
            cout << i << ' ';
        }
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