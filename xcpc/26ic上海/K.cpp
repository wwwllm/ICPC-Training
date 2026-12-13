#include <bits/stdc++.h>
#define int long long
using namespace std;

struct DSU
{
    vector<int> f, siz, val;
    int cnt;

    DSU() {}
    DSU(int n) { init(n); }

    void init(int n)
    {
        f.resize(n);
        iota(f.begin(), f.end(), 0);
        siz.assign(n, 1);
        cnt = n;
        val.assign(n, 0);
    }

    int find(int x)
    {
        return x == f[x] ? f[x] : f[x] = find(f[x]);
    }
    bool merge(int x, int y)
    {
        x = find(x);
        y = find(y);
        if (val[x] < val[y])
            swap(x, y);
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
    int n;
    cin >> n;
    vector<int> p(n);
    for (auto &x : p)
        cin >> x;
    vector<int> val(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> val[i];
    vector<array<int, 3>> e;
    priority_queue<int> pq;
    int cur = 0;
    for (int i = 0; i < n && cur <= n; i++)
    {
        vector<int> tmp;
        while (pq.size() && pq.top() > p[i] && cur <= n)
        {
            auto u = pq.top();
            e.push_back({u, p[i], (int)pq.size()});
            cur++;
            tmp.push_back(u);
            pq.pop();
        }
        pq.push(p[i]);
        for (auto x : tmp)
            pq.push(x);
    }
    if (cur > n)
    {
        cout << -1 << '\n';
        return;
    }
    DSU dsu(n + 1);
    dsu.val = val;
    vector adj(n + 1, vector<array<int, 2>>());
    vector<int> x;
    int m = e.size();
    for (int i = 0; i < m; i++)
    {
        auto [u, v, pos] = e[i];
        if (dsu.merge(u, v))
        {
            adj[u].push_back({v, i});
            adj[v].push_back({u, i});
        }
        else
        {
            x.push_back(i);
        }
    }
    int ans = 0;
    vector<int> c(m, -1);
    auto root = dsu.f;
    {
        vector<int> vis(n + 1);
        for (auto pos : x)
        {
            int rt = dsu.find(e[pos][0]);
            if (vis[rt])
            {
                cout << -1 << '\n';
                return;
            }
            vis[rt] = 1;
            root[rt] = e[pos][0];
            ans += val[e[pos][0]];
            c[pos] = e[pos][0];
        }
    }
    // for (int i = 1; i <= n; i++)
    // {
    //     if (dsu.find(i) == i)
    //         cerr << i << ' ' << root[i] << " \n"[i == n];
    // }

    auto dfs = [&](auto &&self, int u, int f) -> void
    {
        for (auto [v, pos] : adj[u])
        {
            if (v == f)
                continue;
            c[pos] = v;
            ans += val[v];
            self(self, v, u);
        }
    };
    for (int i = 1; i <= n; i++)
    {
        if (dsu.find(i) == i)
        {
            dfs(dfs, root[i], 0);
        }
    }
    cout << ans << '\n'
         << m << '\n';
    for (int i = 0; i < m; i++)
    {
        cout << e[i][2] << ' ' << c[i] << '\n';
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