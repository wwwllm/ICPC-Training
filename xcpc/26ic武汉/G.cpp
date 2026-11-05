#include <bits/stdc++.h>
#define int long long

using namespace std;

void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    auto check = [&](int len) -> bool
    {
        int q = len / (n - 1);
        int r = len % (n - 1);
        if (q == 0)
            return 1;
        int need = 0;
        int mn = r ? 1 + (q - 1) / 2 : q / 2;
        int cur = 0;
        int cnt = 0;
        for (int i = 1; i <= n; i++)
        {
            need += max(0LL, mn - a[i]);
            cur += min(a[i], q);
            if (a[i] > q)
                cnt++;
        }
        if (r)
            cur += min(r - 1, cnt);
        need = max(need, len - cur);
        return need <= k;
    };
    int l = 0, r = 1e18;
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

    int T = 1;
    cin >> T;
    while (T--)
    {
        solve();
    }
    return 0;
}