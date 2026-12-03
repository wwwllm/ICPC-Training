#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    int ans = 0;
    int cnt = n - k + 1;
    vector<int> dp(n, 1);
    ans += 1 >= cnt;
    for (int i = n - 2; i >= 0; i--)
    {
        if (a[i] == a[i + 1])
            dp[i] = dp[i + 1] + 1;
        ans += dp[i] >= cnt;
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