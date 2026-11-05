#include <bits/stdc++.h>

#define int long long
using namespace std;

void solve()
{
    int n;
    cin >> n;
    int N = 1LL << n;
    vector<int> a(2 * N);
    vector<int> lson(2 * N), rson(2 * N);
    for (int i = 1; i < N; i++)
    {
        lson[i] = i << 1, rson[i] = i << 1 | 1;
    }
    for (int i = N; i < 2 * N; i++)
    {
        cin >> a[i];
    }

    vector<int> f(2 * N), g(2 * N), ans(2 * N);

    for (int i = N; i < 2 * N; i++)
    {
        f[i] = ans[i] = a[i];
    }

    for (int i = N - 1; i >= 1; i--)
    {
        int u = lson[i], v = rson[i];
        f[i] = min(f[u], f[v]);
        g[i] = max({g[u] + g[v], ans[u] - f[v], ans[v] - f[u]});
        ans[i] = max({ans[u], ans[v], g[u] + g[v]});
    }
    cout << ans[1] << '\n';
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