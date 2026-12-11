#include <bits/stdc++.h>

#define int long long
using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<int> a(2 * n);
    for (int i = 0; i < 2 * n; i++)
    {
        if (i & 1)
            a[i] = 2;
        else
            a[i] = -1;
    }
    a[0] = 1 + 2 * (n - 2);
    a.back() = 1;

    for (int i = 0; i < 2 * n; i++)
    {
        cout << a[i] << " \n"[i == 2 * n - 1];
    }
    // int res1 = 0;
    // for (int i = 0; i < 2 * n; i += 2)
    // {
    //     res1 += a[i] * a[i + 1];
    // }
    // int res2 = a[0] * a[2 * n - 1];
    // for (int i = 1; i < 2 * n - 1; i += 2)
    // {
    //     res2 *= (a[i] + a[i + 1]);
    // }
    // cerr << res1 << ' ' << res2 << '\n';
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