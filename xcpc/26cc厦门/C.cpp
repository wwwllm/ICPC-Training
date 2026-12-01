#include <bits/stdc++.h>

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
        b >>= 1;
        (a *= a) %= mod;
    }
    return res;
}
int inv(int x)
{
    return exp(x, mod - 2);
}

void solve()
{
    int n, k;
    cin >> n >> k;
    int m = n * (n - 1) / 2 % mod;
    vector<int> dp(m + 1);
    vector<int> pre(m + 1);
    dp[0] = 1;
    pre[0] = pre[1] = 1;
    for (int i = 2; i <= n; i++)
    {
        for (int d = 1; d <= i * (i - 1) / 2; d++)
        {
            dp[d] = (pre[d] - (d - i < 0 ? 0LL : pre[d - i]) + mod) % mod;
        }
        pre[0] = dp[0];
        for (int d = 1; d <= min(m, i * (i + 1) / 2); d++)
        {
            pre[d] = (pre[d - 1] + dp[d]) % mod;
        }
    }
    int ans = 0;
    for (int d = 0; d <= m; d++)
    {
        (ans += dp[d] * exp(m - d, k)) %= mod;
    }
    (ans *= exp(m, k * (mod - 2) % (mod - 1))) %= mod;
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