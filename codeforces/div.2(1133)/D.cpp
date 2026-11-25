#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 998244353;

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    vector<int> s;
    s.push_back(1);
    for (int i = 1; i < n; i++)
    {
        if (a[i] == a[i - 1] + 1)
        {
            s.push_back(1);
        }
        else if (a[i] == a[i - 1] + 2)
        {
            s.push_back(0);
            s.push_back(1);
        }
        else
        {
            s.push_back(0);
            s.push_back(0);
            s.push_back(1);
        }
    }
    s.push_back(0);

    int m = s.size();

    int ans = n * (n + 1) / 2 % MOD;
    vector<int> dp1(m + 1, 1);
    vector<int> dp2(m + 1, 0);

    for (int i = 1; i < m; i++)
    {
        if (s[i - 1])
            dp2[i + 1] = 1;
        if (i >= 2 && s[i - 1] && s[i - 2])
        {
            dp1[i + 1] += dp1[i - 2];
            dp2[i + 1] += dp2[i - 2];
        }
        if (i >= 3 && s[i - 1] && s[i - 2] && s[i - 3])
        {
            dp1[i + 1] += dp1[i - 3];
            dp2[i + 1] += dp2[i - 3];
        }
        dp1[i + 1] %= MOD;
        dp2[i + 1] %= MOD;
        ans = (ans + dp1[i + 1] - 1 + dp2[i + 1]) % MOD;
    }

    for (int i = 1; i < m; i++)
    {
        if (s[i - 1])
        {
            ans = (ans + dp1[i - 1] + dp2[i - 1]) % MOD;
        }
    }

    s.push_back(0);
    s.push_back(0);
    for (int i = 0; i < m; i++)
    {
        if (s[i])
            ans = (ans - 2) % MOD;
        if (s[i] && s[i + 1])
            ans = (ans - 1) % MOD;
        if (s[i] && s[i + 2])
            ans = (ans - 1) % MOD;
    }

    ans = (ans % MOD + MOD) % MOD;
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