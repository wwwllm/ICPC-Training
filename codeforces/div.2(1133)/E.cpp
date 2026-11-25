#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n, l;
    cin >> n >> l;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    ranges::sort(a);
    int N = sqrt(l - 1);
    vector<int> pre(n + 1);
    pre[0] = a[0];
    for (int i = 1; i < n; i++)
    {
        pre[i] = pre[i - 1] + a[i];
    }
    int ans = LLONG_MAX;
    for (int i = 1; i <= N; i++)
    {
        int mx = (l - 1) / i;
        int pos = ranges::lower_bound(a, i) - a.begin();
        int cost = 0;
        if (pos <= n - 2)
        {
            cost += pre[n - 2] - (pos == 0 ? 0 : pre[pos - 1]) - (n - pos - 1) * i;
        }
        cost += max(a.back() - mx, 0LL);
        ans = min(ans, cost);
    }
    ans = min(ans, pre[n - 2]);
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