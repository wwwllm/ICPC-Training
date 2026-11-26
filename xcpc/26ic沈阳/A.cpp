#include <bits/stdc++.h>
#define int long long
using namespace std;

using i128 = __int128_t;
std::ostream &operator<<(std::ostream &os, i128 n)
{
    if (n == 0)
    {
        return os << 0;
    }
    std::string s;
    while (n > 0)
    {
        s += char('0' + n % 10);
        n /= 10;
    }
    std::reverse(s.begin(), s.end());
    return os << s;
}
void solve()
{
    int n;
    cin >> n;
    vector<array<int, 2>> a(n);
    int N = 1;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i][0] >> a[i][1];
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < a[i][1]; j++)
        {
            N *= a[i][0];
        }
    }
    vector<pair<int, vector<int>>> p;
    auto dfs = [&](auto &&self, int pos, int val, vector<int> &cnt) -> void
    {
        if (pos == n)
        {
            p.emplace_back(val, cnt);
            return;
        }
        int cur = 1;
        for (int i = 0; i <= a[pos][1]; i++)
        {
            cnt[pos] = i;
            self(self, pos + 1, val * cur, cnt);
            cur *= a[pos][0];
            cnt[pos] = 0;
        }
    };
    {
        vector<int> tmp(n, 0);
        dfs(dfs, 0, 1, tmp);
    }
    ranges::sort(p);
    int M = p.size();

    auto check = [&](int x, vector<int> &cnt, int rank)
    {
        if (x == 1)
            return 1;
        if (N % x != 0)
            return 0;
        if (x > N)
            return 0;
        int siz = 1;
        for (int i = 0; i < n; i++)
        {
            siz *= cnt[i] + 1;
        }
        if (rank % (siz - 1) != 0)
            return 0;
        int d = rank / (siz - 1);
        for (int i = d; i < rank; i += d)
        {
            if (x % p[i].first != 0)
                return 0;
        }
        return 1;
    };
    auto Euler = [&](vector<int> &cnt, int x) -> i128
    {
        i128 res = x;
        for (int i = 0; i < n; i++)
        {
            if (a[i][1] - cnt[i] != 0)
            {
                res = res * (i128)(a[i][0] - 1);
                res /= a[i][0];
            }
        }
        return res;
    };
    i128 ans = 0;
    for (int i = 0; i < M; i++)
    {
        auto [g, G] = p[i];
        if (!check(g, G, i))
            continue;
        ans += Euler(G, N / g);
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