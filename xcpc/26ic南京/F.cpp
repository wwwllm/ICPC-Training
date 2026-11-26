#include <bits/stdc++.h>
#define int long long
using namespace std;

vector<int> val = {1000, 200, 300, 400, 500, 600};

void solve()
{
    array<int, 6> a;
    for (int i = 0; i < 6; i++)
        cin >> a[i];

    int res = 0;
    int cnt = *ranges::min_element(a);
    if (cnt > 3)
    {
        int take = cnt - 3;
        res += 1500 * take;
        for (int i = 0; i < 6; i++)
            a[i] -= take;
    }

    int ans = res;
    for (int i = 0; i <= 3; i++)
    {
        for (int k = 0; k <= 2; k++)
        {
            auto tmp1 = a;
            for (int x = 0; x < 6; x++)
            {
                tmp1[x] -= i;
                if (x != 5)
                    tmp1[x] -= k;
            }
            if (*ranges::min_element(tmp1) < 0)
                continue;

            int max_j = *min_element(tmp1.begin() + 1, tmp1.end());
            for (int j = max(0LL, max_j - 2); j <= max_j; j++)
            {
                auto tmp = tmp1;
                for (int x = 1; x < 6; x++)
                    tmp[x] -= j;

                int res1 = res + i * 1500 + j * 750 + k * 500;
                for (int d = 0; d < 6; d++)
                {
                    int c = tmp[d] / 3;
                    res1 += c * val[d];
                    tmp[d] -= c * 3;
                    if (d == 0)
                        res1 += tmp[d] * 100;
                    if (d == 4)
                        res1 += tmp[d] * 50;
                }
                ans = max(ans, res1);
            }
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