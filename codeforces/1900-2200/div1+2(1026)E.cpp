#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> cnt(n + 1);
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        cnt[x]++;
    }

    auto check = [&](int x) -> bool
    {
        auto c = cnt;
        int S = k + n + 2 * x - 1;
        int cur = 0;
        for (int i = n; i >= 1; i--)
        {
            while (c[i])
            {
                c[i]--;
                if (i <= S)
                {
                    S--;
                }
                else
                {
                    cur++;
                    if (cur > x)
                        return false;
                    c[(i + 1) / 2] += 2;
                }
            }
        }
        return true;
    };

    int l = -1, r = n;
    while (r - l > 1)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid;
    }

    cout << n + 2 * r << '\n';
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