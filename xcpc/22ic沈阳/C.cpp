#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n, d;
    cin >> n >> d;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    int ans = 0;
    for (int i = 0; i < n; i++)
    {
        int l = a[i], r = a[i] + d;
        auto aa = a;
        if (aa[0] < l)
            aa[0] = l;
        if (aa[0] > r)
            aa[0] = r;
        int tmp = 0;
        for (int i = 1; i < n; i++)
        {
            if (aa[i] < l)
                aa[i] = l;
            if (aa[i] > r)
                aa[i] = r;
            tmp += abs(aa[i] - aa[i - 1]);
        }
        ans = max(ans, tmp);
    }
    for (int i = 0; i < n; i++)
    {
        int l = a[i] - d, r = a[i];
        auto aa = a;
        if (aa[0] < l)
            aa[0] = l;
        if (aa[0] > r)
            aa[0] = r;
        int tmp = 0;
        for (int i = 1; i < n; i++)
        {
            if (aa[i] < l)
                aa[i] = l;
            if (aa[i] > r)
                aa[i] = r;
            tmp += abs(aa[i] - aa[i - 1]);
        }
        ans = max(ans, tmp);
    }
    cout << ans << '\n';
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