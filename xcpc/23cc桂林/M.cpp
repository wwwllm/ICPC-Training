#include <bits/stdc++.h>

#define int long long
using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i] >> b[i];
    }
    if (n == 1)
    {
        cout << max(a[1], b[1]) << '\n';
        return;
    }
    auto check = [&](int x) -> bool
    {
        vector<int> d(n + 1);
        vector<int> pre(n + 1);
        int sum = 0;
        for (int i = 1; i <= n; i++)
        {
            sum += a[i] >= x;
            d[i] = (b[i] >= x) - (a[i] >= x);
            pre[i] = pre[i - 1] + d[i];
        }
        int res = sum;
        int mi = 0;
        for (int i = 1; i <= n; i++)
        {
            int tmp = pre[i] - mi;
            res = max(res, sum + tmp);
            mi = min(pre[i], mi);
        }
        return res >= (n + 1) / 2;
    };
    int l = 0, r = 1e9 + 1;
    while (l + 1 != r)
    {
        int mid = l + r >> 1;
        if (check(mid))
            l = mid;
        else
            r = mid;
    }
    cout << l << '\n';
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