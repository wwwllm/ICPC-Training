#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353, N = 12500000;
vector<int> p2(N + 1);
void init()
{
    p2[0] = 1;
    for (int i = 1; i <= N; i++)
    {
        p2[i] = p2[i - 1] * 2 % mod;
    }
}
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
struct EBCC
{
    int n;
    vector<vector<array<int, 2>>> adj;
    vector<array<int, 2>> e;
    vector<int> dfn, low, bel, siz;
    vector<int> brg;
    vector<int> stk;
    int cur, cnt;
    EBCC() {};
    EBCC(int n)
    {
        init(n);
    }
    void init(int n)
    {
        this->n = n;
        adj.assign(n, {});
        dfn.assign(n, -1);
        low.assign(n, -1);
        bel.assign(n, -1);
        e.clear();
        stk.clear();
        siz.clear();
        cur = cnt = 0;
    }
    void add(int u, int v)
    {
        adj[u].push_back({v, (int)e.size()});
        adj[v].push_back({u, (int)e.size()});
        e.push_back({u, v});
    }
    void dfs(int u, int fa)
    {
        dfn[u] = low[u] = cur++;
        stk.push_back(u);
        for (auto [v, pos] : adj[u])
        {
            if (pos == fa)
                continue;
            if (dfn[v] == -1)
            {
                dfs(v, pos);
                low[u] = min(low[u], low[v]);
                if (low[v] > dfn[u])
                    brg.push_back(pos);
            }
            else if (bel[v] == -1 && dfn[v] < dfn[u])
            {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u])
        {
            int v;
            int sz = 0;
            do
            {
                v = stk.back();
                stk.pop_back();
                sz++;
                bel[v] = cnt;
            } while (v != u);
            siz.push_back(sz);
            cnt++;
        }
    }
    vector<int> work()
    {
        for (int i = 0; i < n; i++)
        {
            if (dfn[i] == -1)
            {
                dfs(i, -1);
            }
        }
        return bel;
    }
    vector<array<int, 2>> compress()
    {
        vector<array<int, 2>> edges;
        for (int i = 0; i < e.size(); i++)
        {
            auto [u, v] = e[i];
            if (bel[u] != bel[v])
            {
                edges.push_back({bel[u], bel[v]});
            }
        }
        return edges;
    }
};

void solve()
{
    int n, m;
    cin >> n >> m;
    EBCC adj(n);
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj.add(u, v);
    }
    auto bel = adj.work();
    auto siz = adj.siz;
    auto e = adj.compress();
    int N = adj.cnt;
    vector tree(N + 1, vector<int>());
    for (auto [u, v] : e)
    {
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    auto fun = [&](int j) -> int
    {
        if (j < 2)
            return 0;
        return j * (j - 1) / 2;
    };
    vector dp(N + 1, vector<int>());
    auto dfs = [&](auto &&self, int u, int f) -> void
    {
        dp[u].assign(siz[u] + 1, 0);
        dp[u][siz[u]] = 1;
        for (auto v : tree[u])
        {
            if (v == f)
                continue;
            self(self, v, u);
            vector<int> ndp(siz[u] + siz[v] + 1, 0);
            int sz = siz[u] + siz[v];
            for (int i = 0; i <= siz[u]; i++)
            {
                for (int j = 0; j <= siz[v]; j++)
                {
                    (ndp[i] += (mod - 2 * dp[u][i] % mod * dp[v][j] % mod * p2[fun(j)] % mod)) %= mod;
                    (ndp[i + j] += dp[u][i] * dp[v][j]) %= mod;
                }
            }
            dp[u].swap(ndp);
            siz[u] += siz[v];
        }
    };
    dfs(dfs, 0, -1);
    int ans = 0;
    for (int i = 0; i <= n; i++)
    {
        (ans += dp[0][i] * p2[fun(i)] % mod) %= mod;
    }
    (ans *= exp(exp(2, m), mod - 2)) %= mod;
    cout << ans << '\n';
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    // cin >> t;
    init();
    while (t--)
        solve();
    return 0;
}