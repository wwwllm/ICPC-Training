#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353, N = 500;
vector C(N + 1, vector<int>(N + 1));
void init()
{
    C[0][0] = 1;
    for (int n = 1; n <= N; n++)
    {
        C[n][0] = 1;
        for (int m = 1; m <= n; m++)
        {
            C[n][m] = (C[n - 1][m] + C[n - 1][m - 1]) % mod;
        }
    }
};
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    int m = accumulate(a.begin(), a.end(), 0LL);
    vector dp(m + 1, 0LL);
    dp[0] = 1;
    int cur = 0;
    for (int i = 1; i <= n; i++)
    {
        if (!a[i])
            continue;
        vector ndp(m + 1, 0LL);
        for (int l = 0; l <= cur; l++)
        {
            if (!dp[l])
                continue;
            (ndp[l + a[i]] += dp[l]) %= mod;
            for (int x = 0; x < a[i]; x++)
            {
                for (int k = 1; k <= l; k++)
                {
                    (ndp[k + x] += dp[l] * C[l - k + a[i] - x - 1][a[i] - x - 1]) %= mod;
                }
            }
        }
        dp.swap(ndp);
        cur += a[i];
    }
    int ans = 0;
    for (int i = 0; i <= cur; i++)
    {
        (ans += dp[i]) %= mod;
    }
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