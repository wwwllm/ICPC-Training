#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n, m;
    cin >> n >> m;
    bool ok = 0;
    if ((n + 1) * n % 4 != 0 && m * (m + 1) % 4 != 0)
    {
        cout << "No" << '\n';
        return;
    }
    if (n * (n + 1) % 4 != 0)
    {
        ok = 1;
        swap(n, m);
    }
    vector g(n + 1, vector<int>(m + 1));

    vector<int> val(n + 1);
    int cnt = n * (n + 1) / 4 - n;
    // cerr << cnt << '\n';
    int cur = 1;
    for (int i = 2; i <= n; i++)
    {
        if (cnt >= cur)
        {
            val[i] = val[i - 1];
            cnt -= cur;
            cur++;
        }
        else
        {
            val[i] = val[i - 1] ^ 1;
            cur = 1;
        }
    }
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            g[i][j] = val[i];
        }
    }

    auto print = [&]() -> void
    {
        cout << "Yes\n";
        if (ok)
        {
            for (int i = 1; i <= m; i++)
                for (int j = 1; j <= n; j++)
                    cout << g[j][i] << " \n"[j == n];
        }
        else
        {
            for (int i = 1; i <= n; i++)
            {
                for (int j = 1; j <= m; j++)
                    cout << g[i][j] << " \n"[j == m];
            }
        }
    };
    print();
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