#include <bits/stdc++.h>
#include <cassert>

#define int long long
using namespace std;

const int inf = 1e9;
void solve()
{
    int d;
    cin >> d;
    vector<string> s(d);
    int mx = 0;
    bool ok = 1;

    for (int i = 0; i < d; i++)
    {
        cin >> s[i];
        if (ranges::count(s[i], '0') != s[i].size() - 1)
            ok = 0;
        ranges::reverse(s[i]);
        mx = max(mx, (int)s[i].size());
    }
    ranges::sort(s, [&](auto &x, auto &y)
                 { return x.size() > y.size(); });
    if (ok)
    {
        cout << -1 << '\n';
        return;
    }

    vector pre(d, vector<int>());
    vector<int> sum(mx);
    for (int i = 0; i < d; i++)
    {
        int m = s[i].size();
        pre[i].resize(m, -1);
        for (int j = 1; j < m; j++)
        {
            if (s[i][j - 1] == '1')
                pre[i][j] = j - 1;
            else
                pre[i][j] = pre[i][j - 1];
        }

        int cur = 0;
        for (int j = m - 1; j >= 0; j--)
        {
            cur = min(inf, cur * 2 + s[i][j] - '0');

            sum[j] = min(inf, cur + sum[j] - 1);
        }
    }
    vector rk(d + 1, set<array<int, 2>>());
    int f = 0;
    for (int k = 1; k < mx; k++)
    {
        map<int, int> cnt;
        for (int i = 0; i < d; i++)
        {
            if (s[i].size() > k)
            {
                int pos = pre[i][k];
                if (pos == -1)
                    continue;
                cnt[pos]++;
            }
            else
                break;
        }
        int ma = f;
        for (auto [pos, c] : cnt)
        {
            rk[c].insert({k, pos});
            ma = max(ma, c);
        }
        int suf = sum[k];
        if (suf <= ma)
        {
            auto res = *rk[ma].begin();
            cout << k << ' ' << res[0] << ' ' << res[1] << ' ' << ma << '\n';
            return;
        }
        for (int i = 0; i < d; i++)
        {
            if (s[i].size() > k && s[i][k] == '0')
            {
                int pos = pre[i][k];
                if (pos == -1)
                    continue;
                rk[cnt[pos]].erase({k, pos});
                cnt[pos]--;
            }
            if (s[i].size() < k)
                break;
        }
        for (int i = 0; i < d; i++)
        {
            if (s[i].size() > k && s[i][k] == '1')
            {
                int pos = pre[i][k];
                if (pos == -1)
                    continue;
                rk[cnt[pos]].insert({k, pos});
                f = max(f, cnt[pos]);
            }
            if (s[i].size() < k)
                break;
        }
    }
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