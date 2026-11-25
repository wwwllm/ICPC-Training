#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n;
    cin >> n;
    int N = 1;
    unordered_map<int, int> a;
    for (int i = 0; i < n; i++)
    {
        int p, c;
        cin >> p >> c;
        a[p] = c;
    }
    for (auto [x, y] : a)
    {
        while (y--)
            N *= x;
    }
    auto Euler = [&](int x, unordered_map<int, int> &X) -> int
    {
        int res = x;
        for (auto [p, c] : X)
        {
            res *= (p - 1);
            res /= p;
        }
        return res;
    };
    int ans = 0;
    for (auto [p, k] : a)
    {
        int m = N / p;
        auto M = a;
        int d = p - 1;
        int x = p;
        auto mul = [&]()
        {
            x += d;
            if (m % x != 0)
                return 0;
            m /= x;
            int tmp = x;
            for (int d = 2; d <= tmp / d; d++)
            {
                while (tmp % d == 0)
                {
                    M[d] -= 1;
                    tmp /= d;
                }
            }
            if (tmp > 1)
                M[tmp] -= 1;
            return 1;
        };
        while (1)
        {
            ans += Euler(m, M);
            if (!mul())
                break;
        }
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