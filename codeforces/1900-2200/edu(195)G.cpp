#include <bits/stdc++.h>

#define int long long
using namespace std;

const int N = 5000, mod = 998244353;
vector<int> p(N + 1, 1);
void init()
{
    for (int i = 1; i <= N; i++)
    {
        p[i] = p[i - 1] * i % mod;
    }
}
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i < n; i++)
        cin >> a[i];
    int ans = 0;
    vector<int> l(n + 1);
    for (int i = 1; i <= n; i++)
    {
        if (a[i] == a[i - 1])
            l[i] = l[i - 1];
        else
            l[i] = i - 1;
    }
    vector<int> pre(n + 1);
    for (int j = 1; j < n; j++)
    {
        int F = 0, cur = 0;
        int k = 1, sig = 1;
        vector<int> G(n + 1, -1);
        for (int r = j; r >= 1; r = l[r])
        {
            int len = r - l[r];
            if (G[a[r]] != -1)
                break;
            G[a[r]] = cur;
            (F += sig * len * p[n - k] % mod + mod) %= mod;
            (cur += sig * len * p[n - k - 1] % mod + mod) %= mod;
            k++;
            sig *= -1;
        }

        for (int i = 1; i <= n; i++)
        {
            if (G[i] == -1)
                G[i] = cur;

            int cnt = j * p[n - 1] % mod;

            if (i != a[j])
                (cnt += G[i]) %= mod;
            else
                (cnt += mod - F) %= mod;

            int res = (cnt + mod - pre[i]) % mod;
            ans ^= res * i * j;
            pre[i] = cnt;
        }
    }

    cout << ans << '\n';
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