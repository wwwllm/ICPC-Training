#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n, m;
    cin >> n >> m;
    string a, b;
    cin >> a >> b;
    a = ' ' + a, b = ' ' + b;

    auto calc = [&](string &a, string &b)
    {
        int n = a.size() - 1, m = b.size() - 1;
        int be = 0, lst = 0;
        vector<int> len;

        for (int i = 1; i <= m; i++)
        {
            if (b[i] == 'W')
            {
                if (!be)
                    be = i;
                if (lst)
                    len.push_back(i - lst - 1);
                lst = i;
            }
        }

        ranges::sort(len);
        int k = len.size();
        vector<int> pre(k + 1);
        for (int i = 0; i < k; i++)
            pre[i + 1] = pre[i] + len[i];

        int la = 0;
        for (int i = 1; i <= n; i++)
        {
            if (a[i] == 'W')
            {
                la = i;
                continue;
            }

            int ans = 0;
            if (la)
            {
                int l = la, r = l + m;
                if (lst)
                    r = max(r, lst + i - 1);
                ans = r - l + 1;
            }
            else if (!lst)
            {
                ans = 1;
            }
            else
            {
                ans = lst + i - be + 1;
                int pos = ranges::lower_bound(len, i - 1) - len.begin();
                int d = pre[k] - pre[pos];
                ans -= d - (k - pos) * (i - 1);
            }

            cout << ans << " ";
        }
        cout << '\n';
    };

    calc(a, b);
    calc(b, a);
}

signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t;
    cin >> t;
    while (t--)
        solve();
    return 0;
}