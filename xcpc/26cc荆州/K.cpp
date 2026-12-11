#include <bits/stdc++.h>

#define int long long
using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1), ra(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        ra[a[i]] = i;
    }

    auto check = [&](int x, int y, vector<int> &row) -> bool
    {
        for (auto i : {x - 1, x + 1})
        {
            if (i <= 0 || i > n || ranges::count(row, i) != 0)
                continue;
            if (abs(a[i] - y) <= 1)
                return 1;
        }
        return 0;
    };
    auto check3 = [&](vector<int> col) -> bool
    {
        if (col.size() != 3)
            return 0;
        ranges::sort(col);
        for (int i = 1; i < 3; i++)
        {
            if (col[i] == col[i - 1])
                return 0;
        }
        vector<int> row;
        for (auto y : col)
        {
            if (y <= 0 || y > n)
                return 0;
            row.push_back(ra[y]);
        }
        for (auto y : col)
        {
            for (auto x : row)
            {
                if (!check(x, y, row))
                    return 0;
            }
        }
        return 1;
    };
    for (int i = 2; i < n; i++)
    {
        vector<int> col = {a[i - 1] - 1, a[i - 1] + 1, a[i + 1] - 1, a[i + 1] + 1};
        for (auto c1 : col)
        {
            for (auto c2 : col)
            {
                for (auto c3 : col)
                {
                    if (check3({c1, c2, c3}))
                    {
                        cout << n - 3 << '\n';
                        return;
                    }
                }
            }
        }
    }

    auto check2 = [&](vector<int> col) -> bool
    {
        if (col.size() != 2)
            return 0;
        if (col[0] == col[1])
            return 0;
        vector<int> row;
        for (auto y : col)
        {
            if (y <= 0 || y > n)
                return 0;
            row.push_back(ra[y]);
        }
        for (auto y : col)
        {
            for (auto x : row)
            {
                if (!check(x, y, row))
                    return 0;
            }
        }
        return 1;
    };

    for (int i = 1; i <= n; i++)
    {
        vector<int> col = {a[i - 1] - 1, a[i - 1] + 1, a[i + 1] - 1, a[i + 1] + 1};
        for (auto c1 : col)
        {
            for (auto c2 : col)
            {
                if (check2({c1, c2}))
                {
                    cout << n - 2 << '\n';
                    return;
                }
            }
        }
    }
    vector<int> tmp;
    for (int i = 1; i <= n; i++)
    {
        if (check(i, a[i], tmp))
        {
            cout << n - 1 << '\n';
            return;
        }
    }
    cout << n << '\n';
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