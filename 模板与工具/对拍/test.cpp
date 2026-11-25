#include <bits/stdc++.h>
#include <cassert>
#define int long long
using namespace std;

const int N = 1e6;
vector<int> p10(7);
vector<int> dp(N + 1, 0);
vector<pair<array<int, 6>, int>>
    D = {
        {{3, 0, 0, 0, 0, 0}, 1000},
        {{0, 3, 0, 0, 0, 0}, 200},
        {{0, 0, 3, 0, 0, 0}, 300},
        {{0, 0, 0, 3, 0, 0}, 400},
        {{0, 0, 0, 0, 3, 0}, 500},
        {{0, 0, 0, 0, 0, 3}, 600},
        {{1, 1, 1, 1, 1, 1}, 1500},
        {{0, 1, 1, 1, 1, 1}, 750},
        {{1, 1, 1, 1, 1, 0}, 500},
        {{1, 0, 0, 0, 0, 0}, 100},
        {{0, 0, 0, 0, 1, 0}, 50}};
vector<int> val = {1000, 200, 300, 400, 500, 600};
void init()
{
    p10[0] = 1;
    for (int i = 1; i <= 6; i++)
        p10[i] = p10[i - 1] * 10;
    dp[0] = 0;
    for (int mask = 1; mask < N; mask++)
    {
        int res = 0;
        for (auto [d, val] : D)
        {
            int nmsk = mask;
            for (int b = 0; b < 6 && nmsk != -1; b++)
            {
                int w1 = nmsk % p10[b + 1] / p10[b];
                if (w1 < d[b])
                    nmsk = -1;
                nmsk -= d[b] * p10[b];
            }
            if (nmsk >= 0 && nmsk < N)
            {
                res = max(dp[nmsk] + val, res);
            }
        }
        dp[mask] = res;
    }
}
void solve()
{
    array<int, 6> a;
    for (int i = 0; i < 6; i++)
    {
        cin >> a[i];
    }
    int res = 0;
    for (int i = 0; i < 6; i++)
    {
        if (a[i] >= 10)
        {
            int cnt = (a[i] - 9 + 2) / 3;
            a[i] -= cnt * 3;
            res += val[i] * cnt;
        }
    }
    int mask = 0;
    for (int i = 0; i < 6; i++)
    {
        mask += a[i] * p10[i];
    }
    cout << dp[mask] + res << '\n';
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    cin >> t;
    init();
    while (t--)
        solve();
    return 0;
}