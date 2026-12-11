#include <bits/stdc++.h>

#define int long long
using namespace std;

void solve()
{
    int x, b, d;
    cin >> x >> b >> d;
    if (x <= b)
    {
        cout << 0 << '\n';
        return;
    }
    if (d >= b)
    {
        cout << (x + b - 1) / b - 1 << '\n';
        return;
    }
    int p = 1;
    {
        while (p * 2 * b <= x)
        {
            p *= 2;
        }
    }
    int r = x - p * b;
    cout << min(p + (r + d - 1) / d, 2 * p) - 1 << '\n';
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