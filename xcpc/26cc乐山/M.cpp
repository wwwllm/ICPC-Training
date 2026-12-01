#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<array<int, 3>> a(n);
    for (int i = 0; i < n; i++)
    {
        for (auto &x : a[i])
            cin >> x;
    }
    ranges::sort(a);
    auto query = [&](int a, int b, int c) -> int
    {
        cout << "? " << a << ' ' << b << ' ' << c << endl;
        string s;
        cin >> s;
        return (s[0] - '0') + (s[1] - '0') * 2 + (s[2] - '0') * 4;
    };
    auto answer = [&](int a, int b, int c) -> void
    {
        cout << "! " << a << ' ' << b << ' ' << c << endl;
    };
    auto calc = [&](vector<array<int, 3>> &a) -> vector<array<int, 3>>
    {
        int n = a.size();
        int qa = a[n >> 1][0];
        vector<int> posb;
        for (int i = 0; i < (n >> 1); i++)
        {
            posb.push_back(a[i][1]);
        }
        ranges::sort(posb);
        int qb = posb[posb.size() >> 1];
        vector<int> posc;
        for (int i = n >> 1; i < n; i++)
        {
            posc.push_back(a[i][2]);
        }
        ranges::sort(posc);
        int qc = posc[(posc.size()) >> 1];
        array<int, 3> y = {qa, qb, qc};
        int res = query(qa, qb, qc);
        auto check = [&](array<int, 3> &x, array<int, 3> &y) -> bool
        {
            bool ok = 1;
            for (int i = 0; i < 3; i++)
            {
                int u = (res >> i) & 1;
                ok &= u == (y[i] > x[i]);
            }
            return ok;
        };
        vector<array<int, 3>> na;
        for (int i = 0; i < n; i++)
        {
            if (check(a[i], y))
                na.push_back(a[i]);
        }

        return na;
    };
    while (a.size() > 1)
    {
        a = calc(a);
    }
    if (a.size() == 1)
        answer(a[0][0], a[0][1], a[0][2]);
}
signed main()
{
    // ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    cin >> t;
    while (t--)
        solve();
    return 0;
}