#include <bits/stdc++.h>

#define int long long
using namespace std;

using u64 = unsigned long long;
using u128 = __uint128_t;

constexpr u64 MOD = (1ULL << 61) - 1;
u64 base = std::chrono::steady_clock::now().time_since_epoch().count() % (MOD / 2) + MOD / 4 | 1;
void solve()
{
    int n, m;
    cin >> n >> m;

    vector a(m, vector<int>(n));
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> a[i][j];
            a[i][j]--;
        }
    }
    set<vector<int>> s;

    auto calc = [&](vector<int> &a, vector<int> &b)
    {
        vector<int> c(n);
        for (int i = 0; i < n; i++)
        {
            c[i] = a[b[i]];
        }
        return c;
    };
    for (int i = 0; i < m; i++)
    {
        vector<vector<int>> tmp;
        tmp.push_back(a[i]);
        for (auto c : s)
        {
            tmp.push_back(calc(c, a[i]));
        }

        for (auto res : tmp)
            s.insert(res);
    }
    cout << s.size() << '\n';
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