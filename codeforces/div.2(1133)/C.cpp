#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    int pos = -1;
    int cur = 0;
    vector<int> d(n + 1);
    for (int i = 1; i < n; i++)
    {
        d[i] = abs(a[i] - a[i + 1]);
        if (abs(a[i] - a[i + 1]) > cur)
        {
            cur = abs(a[i] - a[i + 1]);
            pos = i;
        }
    }
    vector<int> pre(n + 1), suf(n + 2);
    for (int i = 1; i <= n; i++)
    {
        pre[i] = max(pre[i - 1], d[i]);
    }
    for (int i = n; i >= 1; i--)
    {
        suf[i] = max(suf[i + 1], d[i]);
    }
    int mx = cur;
    cur = 0;
    for (int r = pos + 1; r <= n; r++)
    {
        if (r > pos + 1)
            cur = max(cur, 2 * d[r - 1]);
        int tmp = abs(a[pos] - 2 * a[r]);
        int nmx = max({pre[pos - 1], tmp, cur, suf[r+1]});
        if (r + 1 <= n)
            nmx = max(nmx, abs(a[pos + 1] * 2 - a[r + 1]));
        mx = min(mx, nmx);
    }
    cur = 0;
    for (int l = pos; l >= 1; l--)
    {
        if (l < pos)
            cur = max(cur, d[l] * 2);
        int tmp = abs(a[pos + 1] - 2 * a[l]);
        int nmx = max({suf[pos + 1], tmp, cur, (l >= 2 ? pre[l - 2] : 0LL)});
        if (l - 1 >= 1)
            nmx = max(nmx, abs(a[l - 1] - 2 * a[pos]));
        mx = min(mx, nmx);
    }
    cout << mx << '\n';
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