#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353, N = 4e5;
vector<int> p(N + 1), ivp(N + 1);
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
int inv(int x) { return exp(x, mod - 2); }

void init()
{
    p[0] = ivp[0] = 1;
    for (int i = 1; i <= N; i++)
        p[i] = p[i - 1] * i % mod;
    ivp[N] = inv(p[N]);
    for (int i = N - 1; i >= 1; i--)
        ivp[i] = ivp[i + 1] * (i + 1) % mod;
}
int C(int n, int m)
{
    if (n < m || n < 0 || m < 0)
        return 0;
    return p[n] * ivp[m] % mod * ivp[n - m] % mod;
}
void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    vector adj(n + 1, vector<int>());
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    if (n == 2)
    {
        if (k == 1)
        {
            cout << max(a[1], a[2]) % mod << '\n';
        }
        else
        {
            cout << (a[1] + a[2]) % mod << '\n';
        }
        return;
    }

    vector<int> mx_down(n + 1), fa(n + 1), siz(n + 1), mx_up(n + 1);
    auto dfs = [&](auto &&self, int u, int f) -> void
    {
        fa[u] = f;
        siz[u] = 1;
        mx_down[u] = a[u];
        for (auto v : adj[u])
        {
            if (v == f)
                continue;
            self(self, v, u);
            siz[u] += siz[v];
            mx_down[u] = max(mx_down[u], mx_down[v]);
        }
    };
    int root = 0;
    for (int i = 1; i <= n; i++)
    {
        if (adj[i].size() >= 2)
        {
            root = i;
            break;
        }
    }
    dfs(dfs, root, 0);
    if (k == n - 1)
    {
        cout << mx_down[root] % mod << '\n';
        return;
    }

    int ans = 0;

    auto calc = [&](auto &&self, int u, int f) -> void
    {
        int s = adj[u].size();
        vector<int> pre(s), suf(s);
        for (int i = 0; i < s; i++)
        {
            int v = adj[u][i];
            if (v == f)
                continue;
            int e = siz[v] - 1;
            pre[i] = suf[i] = mx_down[v];
            (ans += C(n - 1 - e - 1, k - e) % mod * mx_down[v] % mod) %= mod;
        }
        for (int i = 1; i < s; i++)
            pre[i] = max(pre[i - 1], pre[i]);
        for (int i = s - 2; i >= 0; i--)
            suf[i] = max(suf[i + 1], suf[i]);
        for (int i = 0; i < s; i++)
        {
            int v = adj[u][i];
            if (v == f)
                continue;
            int e = siz[v] - 1;
            mx_up[v] = max({mx_up[u], (i == 0 ? 0LL : pre[i - 1]), (i == s - 1 ? 0LL : suf[i + 1]), a[u]});
            (ans += C(e, k - (n - 1 - e - 1)) % mod * mx_up[v] % mod) %= mod;
            self(self, v, u);
        }
    };
    calc(calc, root, 0);
    cout << ans * inv(C(n - 1, k)) % mod << '\n';
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    cin >> t;
    init();
    while (t--)
        solve();
    return 0;
}