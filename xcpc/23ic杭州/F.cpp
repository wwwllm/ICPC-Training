#include <bits/stdc++.h>

#define int long long
using namespace std;

struct LCA
{
    int n, l;
    vector<int> d, dis;
    vector<vector<int>> f;
    vector<vector<array<int, 2>>> adj;

    LCA(int n) : n(n), l(__lg(n) + 1), d(n + 1), f(n + 1, vector<int>(l, 0)), adj(n + 1), dis(n + 1) {}

    void add(int u, int v, int w)
    {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    void work(int rt = 1)
    {
        dfs(rt, 0);
    }

    void dfs(int u, int fa)
    {
        d[u] = d[fa] + 1;
        f[u][0] = fa;
        for (int i = 1; i < l; i++)
        {
            f[u][i] = f[f[u][i - 1]][i - 1];
        }
        for (auto [v, w] : adj[u])
        {
            if (v != fa)
                dis[v] = dis[u] + w, dfs(v, u);
        }
    }

    int query(int u, int v)
    {
        if (d[u] < d[v])
            swap(u, v);
        for (int i = l - 1; i >= 0; i--)
        {
            if (d[f[u][i]] >= d[v])
                u = f[u][i];
        }
        if (u == v)
            return u;
        for (int i = l - 1; i >= 0; i--)
        {
            if (f[u][i] != f[v][i])
            {
                u = f[u][i];
                v = f[v][i];
            }
        }
        return f[u][0];
    }

    int dist(int u, int v)
    {
        return dis[u] + dis[v] - 2 * dis[query(u, v)];
    }
};
void solve()
{
    int n, q;
    cin >> n >> q;
    vector<int> val(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> val[i];
    }
    vector<int> id(n + 1);
    for (int i = 1; i <= n; i++)
    {
        if (val[i] < n)
            id[val[i]] = i;
    }
    LCA adj(n + 1);
    for (int i = 1; i < n; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj.add(u, v, w);
    }
    adj.work();
    vector<array<int, 3>> D(n);
    for (int i = 0; i < n; i++)
    {
        if (id[i] == 0)
            break;
        if (i == 0)
        {
            D[i] = {id[i], id[i], 0};
        }
        else
        {
            int u = id[i];
            D[i] = D[i - 1];
            auto [l, r, len] = D[i];
            int tmp = adj.dist(u, l);
            if (tmp > D[i][2])
            {
                D[i] = {l, u, tmp};
            }
            tmp = adj.dist(u, r);
            if (tmp > D[i][2])
            {
                D[i] = {u, r, tmp};
            }
        }
        // cerr << i << ' ' << D[i][0] << ' ' << D[i][1] << ' ' << D[i][2] << '\n';
    }

    auto check = [&](int x, int v, int k) -> bool
    {
        auto [l, r, _] = D[v];
        if (l == 0 || r == 0)
            return 0;
        return adj.dist(x, l) <= k && adj.dist(x, r) <= k;
    };
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        int l = -1, r = n;
        while (l + 1 != r)
        {
            int mid = l + r >> 1;
            if (check(x, mid, k))
                l = mid;
            else
                r = mid;
        }
        cout << r << '\n';
    }
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    // cin >> t;
    while (t--)
        solve();
    return 0;
}