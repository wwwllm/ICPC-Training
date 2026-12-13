#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353;
void solve()
{
    int n, m;
    cin >> n >> m;
    vector<int> dp(m + 4);
    dp[m + 2] = 1;
    int ans = 0;
    for (int len = 2; len <= n; len++)
    {
        vector<int> ndp(m + 4);
        for (int v = 2; v <= m + 2; v++)
        {
            int l = v / 2 + 1, r = v;
            (ndp[l] += dp[v]) %= mod;
            (ndp[r + 1] = mod - dp[v]) %= mod;
        }
        for (int i = 1; i <= m + 2; i++)
            (ndp[i] += ndp[i - 1]) %= mod;
        dp.swap(ndp);
        // for (int i = 1; i <= m + 2; i++)
        //     cerr << dp[i] << " \n"[i == m + 2];
        (ans += dp[2]) %= mod;
    }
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